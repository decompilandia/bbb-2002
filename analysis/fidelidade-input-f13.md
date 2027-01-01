# Relatório — Frente 13: Input / Touch Android

Plano: `analysis/next2-f13-android.md`. Implementado em `src/input.c` / `src/input.h`,
testes em `src/selftest.c` (bloco 20), build em `CMakeLists.txt` e `Android.mk`.

## Evidência do original

| Fato | Fonte |
|---|---|
| UI do original é dirigida por mouse (janela Win32, mensagens) | `decomp/filtered/clean-08.c:351` `PeekMessageA` (RunMessageLoop `0040f270`) |
| Posição do cursor lida do sistema | `decomp/filtered/clean-34.c:754` `GetCursorPos` |
| Cursor/hover/hit-test por retângulo de mouse | `analysis/func-FUN_00413b10.md` (`DAT_00449588` g_mouseCursor, `Cursor_Update`, `Cursor_Hide`, `UI_PointInRect`, `mouseRect_x/y/w/h` +0xA04..) |
| Framebuffer original 640x480 (fallback de pixel) | `src/window.h` `WINDOW_WIDTH 640`, `WINDOW_HEIGHT 480` |
| `SDL_TouchFingerEvent.x/y` são `float` normalizados 0..1 (SDL_touch.h); o cast `(int32_t)` do código antigo prendia o toque em (0,0) | `analysis/next2-f13-android.md` §1, SDL2 `SDL_touch.h` |
| Valores de keycode SDL2 (SDLK_ESCAPE=27, SDLK_AC_BACK=270, SDLK_UP.., SDLK_F1=1073741882..F12=1073741893) | SDL2 `SDL_keycode.h` (mesmos valores usados em `src/main.c` no stub) |

## O que mudou

- **Coordenadas reais de toque**: `input_touch_coords_from_normalized()` converte
  `tfinger.x/y` (0..1) para pixels da janela com `lroundf()` e clamp em
  `[0, w-1] x [0, h-1]`. `input_pump_events()` obtém o tamanho via
  `SDL_GetWindowFromID(tfinger.windowID)` + `SDL_GetWindowSize()`; sem janela cai
  no framebuffer original 640x480 (`window.h`).
- **Dedo primário**: `primary_finger_id` / `has_primary_touch`; primeiro dedo a
  tocar é o primário, os demais não mexem no mouse e não são promovidos quando o
  primário solta.
- **Toque emula mouse**: `input_set_touch_emulates_mouse()` (padrão `true` em
  `__ANDROID__`, `false` nos demais builds). Primário gera `MOUSE_DOWN` /
  `MOUSE_MOVE` / `MOUSE_UP` com botão esquerdo, atualizando `mouse_x`, `mouse_y` e
  `mouse_down[MOUSE_BUTTON_LEFT]`.
- **Botão voltar**: `input_keycode_from_sdl(270 /* SDLK_AC_BACK */)` → `KEY_ESCAPE`.
- **Testabilidade**: o mapeamento de teclas e o processamento de toque
  (`input_touch_down/move/up`, já em pixels) ficaram fora de `#ifdef SDL2_AVAILABLE`,
  então o selftest headless cobre tudo. `sdl_to_keycode` virou
  `input_keycode_from_sdl` (um só caminho, sem duplicação).
- **Estado de toque**: `touch_states` reutiliza slot do mesmo `finger_id` (antes
  duplicava) e continua limitado a 10 dedos.
- **Build**: `src/input.c` incluído em `CMakeLists.txt` (`LIB_SOURCES`) e
  `Android.mk` (não estava em nenhum dos dois; o `Makefile` já compila por wildcard).

## Inferências (marcadas)

- Dedo primário emulando mouse, ligado por padrão só em `__ANDROID__` — inferência
  de plataforma (plano itens 2/3); o original não tem toque, só mouse.
- `SDLK_AC_BACK` → `KEY_ESCAPE` — inferência (plano item 4).
- Fallback 640x480 quando a janela SDL não é encontrada — usa o framebuffer
  original documentado em `window.h`.

## Não implementado (sem evidência / fora do dono)

- `android/app/src/main/AndroidManifest.xml` e `build.gradle`: não existem no repo
  (`analysis/r21-android-apk.md` já registrava "Missing"); criar pacote/activity/
  orientação seria inventar estrutura de app. `screenOrientation="portrait"` fica
  pendente.
- Itens 9/10 do plano (janela/render em portrait, hitboxes maiores): dependem de
  módulos de render/UI inexistentes ou de texto inventado; o input já entrega o
  ponto convertido em pixels, como o plano pede.
- Item 8 (chamar `input_init()` no `main`): `src/main.c` está em edição por outra
  frente no mesmo working tree e a regra do brief manda integração no main por um
  dono só. Observação: o jogo em janela trata `SDL_FINGER*` via síntese de mouse
  do próprio SDL2 (`SDL_HINT_TOUCH_MOUSE_EVENTS`, padrão ligado), então toque já
  chega como `SDL_MOUSEBUTTONDOWN`; resta ligar o botão voltar (270 → Esc) no
  `handle_event` do main quando a integração for feita.

## Verificação

- `make`: compila com `-Wall -Wextra`, zero warnings.
- `./bbb --selftest`: **154 passed, 0 failed** (21 asserts novos do input).
- Selftest cobre: init/limpeza, conversão normalizada (arredondamento, clamp,
  fallback 640x480), down/move/up de toque, reuso de slot, máximo de 10 dedos,
  fila cheia sem estouro, clear, primário vira mouse, secundário ignorado e não
  promovido, `MOUSE_DOWN/MOVE/UP`, `SDLK_AC_BACK (270) → KEY_ESCAPE`.
