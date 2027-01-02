#!/usr/bin/env python3
"""Build, selftest, and SDL click-to-effect regression with renderer readback.

Run from any directory: python3 tools/teste-jogavel.py [evidence-directory].
Requires the SDL2 runtime and Pillow. Uses SDL's dummy video/audio driver;
no X11 socket or development headers are needed. Screenshots are actual
800x600 RGB565 renderer output, losslessly converted to PNG.
"""
from pathlib import Path
import hashlib
import json
import os
import shlex
import subprocess
import sys
import tempfile
from PIL import Image

ROOT = Path(__file__).resolve().parent.parent
OUTPUT = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else ROOT / 'analysis/bugs-jogador'
OUTPUT.mkdir(parents=True, exist_ok=True)
TEMP = OUTPUT / '.tmp'
TEMP.mkdir(exist_ok=True)
ENV = dict(os.environ, SDL_AUDIODRIVER='dummy', SDL_VIDEODRIVER='dummy',
           TMPDIR=str(TEMP), BBB_BUG_SHOTS_DIR=str(OUTPUT / 'selftest-shots'))
FLAGS = ['-O2', '-Wall', '-Wextra', '-Werror', '-std=gnu99', '-Isrc', '-DBBB_SDL_STUB']


def run(label, command):
    print(label + ': ' + shlex.join(map(str, command)), flush=True)
    with (OUTPUT / (label + '.log')).open('w') as log:
        result = subprocess.run(command, cwd=ROOT, env=ENV, stdout=log,
                                stderr=subprocess.STDOUT, timeout=300)
    if result.returncode:
        print((OUTPUT / (label + '.log')).read_text(errors='replace')[-8000:])
        raise SystemExit(f'{label}: FAILED ({result.returncode})')


run('clean', ['make', 'clean'])
run('build', ['make', 'CFLAGS=' + ' '.join(FLAGS)])
run('selftest', [str(ROOT / 'bbb'), '--selftest'])
summary = next((line for line in reversed((OUTPUT / 'selftest.log').read_text(errors='replace').splitlines())
                if line.startswith('=== Summary:')), '')
if '0 failed' not in summary:
    raise SystemExit('Missing successful selftest summary')
print(summary, flush=True)
sources = sorted(str(p.relative_to(ROOT)) for p in (ROOT / 'src').glob('*.c')
                 if p.name not in ('main.c', 'audio_events.c'))
with tempfile.TemporaryDirectory(prefix='bbb-player-build-', dir=TEMP) as temp:
    binary = Path(temp) / 'player-check'
    run('playable-build', shlex.split(os.environ.get('CC', 'cc')) + FLAGS + sources +
        ['tools/player_check.c', 'tools/options_audio_probe.c', '-o', str(binary), '-lm', '-ldl'])
    for pattern in ('[0-9][0-9]*.ppm', '[0-9][0-9]*.png'):
        for old in OUTPUT.glob(pattern):
            old.unlink()
    run('playable', [str(binary), str(OUTPUT)])

screens = {}
for ppm in sorted(OUTPUT.glob('[0-9][0-9]*.ppm')):
    png = ppm.with_suffix('.png')
    with Image.open(ppm) as im:
        assert im.size == (800, 600)
        im.save(png)
        with Image.open(png) as converted:
            assert converted.tobytes() == im.tobytes()
    screens[png.name] = {'ppm_sha256': hashlib.sha256(ppm.read_bytes()).hexdigest(),
                         'png_sha256': hashlib.sha256(png.read_bytes()).hexdigest()}
assert len(screens) == 37, f'Expected 37 screenshots, got {len(screens)}'
manifest = {'driver': 'SDL2 dummy / software renderer', 'input': 'SDL_PushEvent mouse down/up; actual main.c handler',
            'readback': 'SDL_RenderReadPixels RGB565; 800x600 samples equal scaled 640x480 framebuffer', 'selftest': summary,
            'audio': 'production backend snapshot under SDL audio lock; integer percent and PCM energy, no PCM exported',
            'flags': FLAGS, 'sources': {}, 'screenshots': screens}
for name in ['extracted/BBB.DAT', 'BBB.exe']:
    manifest['sources'][name] = hashlib.sha256((ROOT / name).read_bytes()).hexdigest()
(OUTPUT / 'manifest.json').write_text(json.dumps(manifest, indent=2) + '\n')
print(f'PLAYER PASS: {len(screens)} captured screens; inspect PNGs before delivery.', flush=True)
