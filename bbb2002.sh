#!/bin/bash
# PortMaster launcher for Big Brother Brasil 2002 (Frente 12).
#
# Original data requirement (evidence in src/portmaster.h):
#   extracted/BBB.DAT       24261121 bytes  SHA-256 76f3d92d...8d95d9
#   extracted/BBBSOUND.DAT  23654868 bytes  SHA-256 0d2b60f0...b49bb8
#   extracted/BBBMUSIC.DAT   9270460 bytes  SHA-256 dd708369...fceb5ef
#
# The port reads bbb.cfg, bbb_save.sav and extracted/*.DAT relative to its
# working directory (src/main.c), so this script only fixes GAME_DIR and
# forwards every argument unchanged. Headless options (--play, --season,
# --selftest, --verify-dat, --help, --screenshot*) never initialise SDL
# video (main.c handles them before SDL_Init), so they run without a display.

set -u

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
GAME_DIR="$SCRIPT_DIR"
DATA_DIR="$GAME_DIR/extracted"
DAT_FILE="$DATA_DIR/BBB.DAT"
GPTK_FILE="$GAME_DIR/bbb2002.gptk"

if [ -x "$GAME_DIR/bbb2002" ]; then
    GAME_BIN="$GAME_DIR/bbb2002"
elif [ -x "$GAME_DIR/bbb" ]; then
    GAME_BIN="$GAME_DIR/bbb"
else
    echo "[bbb2002] ERRO: executavel bbb2002 (ou bbb) nao encontrado em $GAME_DIR" >&2
    exit 1
fi

headless=0
for arg in "$@"; do
    case "$arg" in
        --play|--season|--selftest|--verify-dat|--screenshot|--screenshot-menu|--help|-h|--ajuda|--creditos)
            headless=1 ;;
    esac
done

# Frente 18: valida os 3 DATs originais (existencia + SHA-256/tamanho),
# nao so o BBB.DAT.
for dat_name in BBB.DAT BBBSOUND.DAT BBBMUSIC.DAT; do
    dat_path="$DATA_DIR/$dat_name"
    if [ ! -f "$dat_path" ]; then
        echo "[bbb2002] ERRO: $dat_path nao encontrado" >&2
        echo "[bbb2002] Coloque BBB.DAT, BBBSOUND.DAT e BBBMUSIC.DAT em $DATA_DIR" >&2
        exit 1
    fi
    if ! "$GAME_BIN" --verify-dat "$dat_path" >/dev/null 2>&1; then
        echo "[bbb2002] ERRO: $dat_path nao confere com o original (SHA-256/tamanho)" >&2
        exit 1
    fi
done

GPTOKEYB_PID=""
if [ "$headless" -eq 0 ]; then
    export SDL_VIDEODRIVER="${SDL_VIDEODRIVER:-kmsdrm}"
    export SDL_AUDIODRIVER="${SDL_AUDIODRIVER:-alsa}"
    export LD_LIBRARY_PATH="$GAME_DIR/libs:$GAME_DIR:${LD_LIBRARY_PATH:-}"
    if command -v gptokeyb >/dev/null 2>&1 && [ -f "$GPTK_FILE" ]; then
        gptokeyb "$(basename "$GAME_BIN")" -c "$GPTK_FILE" >/dev/null 2>&1 &
        GPTOKEYB_PID="$!"
    fi
fi

cleanup() {
    if [ -n "$GPTOKEYB_PID" ]; then
        kill "$GPTOKEYB_PID" 2>/dev/null || true
    fi
}
trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

cd "$GAME_DIR" || exit 1
"$GAME_BIN" "$@"
exit $?
