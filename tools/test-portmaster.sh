#!/bin/sh
# Teste headless do pacote PortMaster (Frente 12): sem X11/DISPLAY.
# Uso: sh tools/test-portmaster.sh
set -eu

repo_root=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT HUP INT TERM

sh "$repo_root/tools/package-portmaster.sh" "$tmp/bbb-2002-portmaster.tar.gz" >/dev/null
mkdir -p "$tmp/root"
tar -xzf "$tmp/bbb-2002-portmaster.tar.gz" -C "$tmp/root"

cd "$tmp/root"

headless_env="env -u DISPLAY -u WAYLAND_DISPLAY -u SDL_VIDEODRIVER -u SDL_AUDIODRIVER"

$headless_env ./"BBB 2002.sh" --verify-dat >/dev/null
$headless_env ./"BBB 2002.sh" --selftest > "$tmp/selftest.log"
grep -q "=== Summary: .* 0 failed ===" "$tmp/selftest.log"
$headless_env ./"BBB 2002.sh" --play 100 > "$tmp/play.log"
grep -q "PLAY fim" "$tmp/play.log"
$headless_env ./"BBB 2002.sh" --season 2002 > "$tmp/season.log"
grep -q "1 vivos" "$tmp/season.log"

# DAT corrompido deve ser rejeitado pelo launcher.
: > "$tmp/root/bbb2002/extracted/BBB.DAT"
if $headless_env ./"BBB 2002.sh" --verify-dat >/dev/null 2>&1; then
    echo "ERRO: launcher aceitou DAT corrompido" >&2
    exit 1
fi

echo "PortMaster headless: OK"
