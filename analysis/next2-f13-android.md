# Relatório — Frente 13: Input / Touch Android (BBB 2002)

## 1. Estado atual do que já existe

O módulo `input.c` já implementa uma camada de abstração de entrada com fila de eventos e estado imediato:

- `input_init()` zera fila, estados de teclado, mouse e toque, além de `mouse_x`/`mouse_y`.
- `input_shutdown()` é no-op.
- `input_pump_events()` consome `SDL_PollEvent` e converte para `InputEvent`.
- Teclado: `SDL_KEYDOWN`/`SDL_KEYUP` → `INPUT_EVENT_KEY_DOWN`/`INPUT_EVENT_KEY_UP`, com `sdl_to_keycode()` e `sdl_to_mods()`.
- Mouse: `SDL_MOUSEBUTTONDOWN`/`UP`/`MOTION` → eventos de mouse, com `sdl_to_mousebtn()`.
- Toque: `SDL_FINGERDOWN`/`UP`/`MOTION` → `INPUT_EVENT_TOUCH_DOWN`/`UP`/`MOVE`, com `finger_id`.
- Estado de toque: array estático `touch_states[MAX_TOUCHES]` com `finger_id`, `x`, `y`, `active`.
- Consulta: `input_get_touch_pos(finger_id, &x, &y)`.
- Fila: `push_event()`, `input_poll_event()`, `input_clear_queue()`, `input_post_event()`, `input_get_queue_count()`.
- Estado imediato: `input_is_key_down()`, `input_is_mouse_down()`, `input_get_mouse_pos()`.

### Problema central já visível no código

Em `SDL_FINGERDOWN`, `SDL_FINGERUP` e `SDL_FINGERMOTION`, as coordenadas são obtidas assim:

```c
event.data.touch_event.x = (int32_t)(sdl_event.tfinger.x);
```

No SDL2, `SDL_TouchFingerEvent.x` e `.y` são `float` normalizados de `0.0f` a `1.0f`. O cast direto para `int32_t` produz quase sempre `0`, e apenas `1.0f` exato produz `1`. Portanto, hoje o toque fica efetivamente preso em `(0,0)`/`(1,1)`, tornando alvos de toque inutilizáveis. Esta é a lacuna principal da frente.

## 2. Lacunas concretas rumo a jogável fiel ao original

1. **Coordenadas de toque não convertidas para pixels.**  
   `tfinger.x/y` são normalizados; precisam ser multiplicados pelas dimensões da janela e arredondados. Hoje `touch_states[].x/y` e `touch_event.x/y` ficam incorretos.

2. **Sem dimensão de referência no módulo de input.**  
   `input.c` não guarda `SDL_Window*` nem tamanho lógico. A conversão pode usar `SDL_GetWindowFromID(sdl_event.tfinger.windowID)` durante `input_pump_events()`, mas isso precisa ser implementado e testado.

3. **Sem rastreamento de toque primário.**  
   Para emular mouse em Android, é necessário distinguir o primeiro dedo dos demais. Hoje `touch_states` não marca qual dedo é primário.

4. **Sem compatibilidade com jogo original baseado em mouse.**  
   O original DirectDraw 2D provavelmente é controlado por mouse. Em Android, o toque precisa, em geral, gerar `MOUSE_DOWN`/`MOVE`/`UP` para o dedo primário. Isso é uma adaptação de plataforma, não uma mecânica nova, mas deve ser opcional e configurável (inferência).

5. **Botão voltar do Android não mapeado.**  
   `sdl_to_keycode()` não trata `SDLK_AC_BACK`. Em Android, o botão voltar deve provavelmente virar `KEY_ESCAPE` (inferência).

6. **Orientação portrait não garantida neste módulo.**  
   A correção de input depende de a janela Android estar em portrait. Isso é configuração de manifesto/build, não código de input.

7. **Alvos grandes não são responsabilidade do input.**  
   O input deve entregar coordenadas corretas. O aumento de hitboxes deve ocorrer no módulo de UI/renderização. A frente de input pode apenas garantir precisão e consistência com mouse.

8. **Fila pode descartar eventos silenciosamente.**  
   `push_event()` descarta quando cheia. Aceitável, mas testes devem cobrir comportamento.

9. **Stub mode não exercita conversão SDL.**  
   Em builds sem SDL2, a conversão não pode ser testada diretamente; testes devem usar `input_post_event()` para estado e, quando possível, helpers internos/testáveis.

## 3. Plano de implementação — itens independentes

| Item | Dono / arquivo | Ação concreta |
|---|---|---|
| 1 | `src/input.c` | Corrigir conversão de `SDL_FINGER*` para pixels usando `SDL_GetWindowFromID()` + `SDL_GetWindowSize()`, com arredondamento e clamp. Atualizar `touch_states` e `touch_event` com coordenadas convertidas. |
| 2 | `src/input.h` e `src/input.c` | Adicionar estado de toque primário (`primary_finger_id`, `has_primary_touch`) e opção `touch_emulates_mouse`, com setter `input_set_touch_emulates_mouse(bool)`. Default: `true` em `__ANDROID__`, `false` nos demais (inferência). |
| 3 | `src/input.c` | Na emulação de mouse, gerar `MOUSE_DOWN` no `FINGERDOWN` primário, `MOUSE_MOVE` no `FINGERMOTION` primário e `MOUSE_UP` no `FINGERUP` primário, atualizando `mouse_x`, `mouse_y` e `mouse_down[MOUSE_BUTTON_LEFT]`. |
| 4 | `src/input.c` | Adicionar `case SDLK_AC_BACK: return KEY_ESCAPE;` em `sdl_to_keycode()`. |
| 5 | `src/input.c` | Incluir `<math.h>` e usar `lroundf()` para conversão float→int, evitando truncamento. |
| 6 | `android/app/src/main/AndroidManifest.xml` | Definir `android:screenOrientation="portrait"` e `android:configChanges="orientation|screenSize|keyboardHidden"` (inferência de caminho padrão). |
| 7 | `CMakeLists.txt` e/ou `android/app/build.gradle` | Garantir compilação de `src/input.c`, link com SDL2 e flags Android/NDK (inferência de arquivos reais do repositório). |
| 8 | `src/main.c` ou equivalente | Chamar `input_init()` após criação da janela; opcionalmente `input_set_touch_emulates_mouse(true)` no Android. |
| 9 | Módulo de vídeo/render (`src/video.c` ou equivalente, nome a confirmar) | Garantir janela/render lógico em portrait e dimensões consistentes com os alvos de toque. |
| 10 | Módulo de UI (`src/ui.c` ou equivalente, nome a confirmar) | Aumentar hitboxes dos alvos de toque; o input apenas fornece ponto convertido. |
| 11 | `tests/test_input.c` ou equivalente | Adicionar selftests de estado, fila, toque e emulação. |

## 4. Testes de selftest sugeridos

Asserts nomeados sugeridos:

- `assert_input_init_clears_touch_state`
- `assert_touch_down_tracks_finger`
- `assert_touch_move_updates_position`
- `assert_touch_up_clears_finger`
- `assert_touch_state_respects_max_touches`
- `assert_posted_touch_event_preserves_coordinates`
- `assert_queue_count_after_post`
- `assert_queue_overflow_does_not_crash`
- `assert_clear_queue_empties_pending_events`
- `assert_primary_touch_sets_primary_flag`
- `assert_secondary_touch_does_not_replace_primary`
- `assert_touch_emulation_emits_mouse_down_for_primary`
- `assert_touch_emulation_ignores_secondary_for_mouse`
- `assert_touch_emulation_emits_mouse_up_on_primary_up`
- `assert_back_button_maps_to_escape` (somente build SDL2)

### Observação de validação

A conversão real de coordenadas normalizadas depende de uma janela SDL válida. Em testes unitários sem SDL2, validar indiretamente via `input_post_event()` e estado; a conversão em si deve ser coberta por teste de integração com janela SDL2 headless, se disponível.