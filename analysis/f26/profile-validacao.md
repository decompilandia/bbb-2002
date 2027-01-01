# Auditoria de validação — `src/profile.c` (BBB 2002)

## 1. Entradas aceitas sem validação

| Função | Parâmetro | Validação existente | O que é aceito sem validar |
|---|---|---|---|
| `profile_game_for` | `seed` (`unsigned`) | nenhuma | qualquer valor; overflow aritmético em `seed + (unsigned)player` ocorre por wrap definido para `unsigned` |
| `profile_game_for` | `player` (`int`) | nenhuma | negativo, zero, muito grande; conversão para `unsigned` altera o slot |
| `profile_secret_for` | `seed` (`unsigned`) | nenhuma | qualquer valor; `seed >> 3` aceito sem faixa |
| `profile_secret_for` | `player` (`int`) | nenhuma | negativo/muito grande; `(unsigned)player * 5u` faz wrap definido |
| `profile_prompt_id` | `game` (`int`) | faixa `0..PROFILE_GAME_COUNT-1` | inválido retorna `80`, que está fora da faixa documentada de prompts `81..88` |
| `profile_item_id` | `game`, `index` | faixa de `game` e `index 0..11` | já valida; retorno `0` para inválido |
| `profile_cell_at` | `x`, `y` (`int`) | limites externos e gaps | negativos são rejeitados por `x < 45` etc.; valores dentro da área são mapeados |
| `profile_render` | `game` | clamp para `0` | inválido não sinaliza erro, apenas substitui por `0` |
| `profile_render` | `stage` (`int`) | nenhuma | qualquer inteiro; qualquer valor não-zero é tratado como verdadeiro |
| `profile_render` | `chosen` (`int`) | nenhuma | fora de `0..11`; usado em `90 + chosen`, `profile_item_id`, `chosen % 4`, `chosen / 4` |
| `profile_render` | `secret` (`int`) | nenhuma | fora de `0..11`; comparado com `chosen` |
| `center` (estática) | `text` (`const char *`) | nenhuma | `NULL` possível se `menu_get_string` retornar `NULL` |
| `center` (estática) | `scale` (`int`) | nenhuma | `<= 0`, negativo ou muito grande; `font_measure_text(text) * scale` pode estourar `int` |
| `draw_tile` (estática) | `cols` (`int`) | nenhuma | `<= 0` causaria divisão por zero em `%` e `/` |
| `tile_for` (estática) | `g` (`int`) | nenhuma | índice fora de `0..PROFILE_GAME_COUNT-1` causaria leitura fora de `games[]` |

### Classes pedidas

- **ID fora dos 12 slots:** `profile_render` aceita `chosen` e `secret` fora de `0..11`; `profile_secret_for` sempre reduz para `0..11`, inclusive para `player` inválido; `profile_prompt_id` retorna `80` para `game` inválido.
- **NULL:** não há parâmetro ponteiro público, mas `center` recebe texto de `menu_get_string` sem verificar `NULL`.
- **NaN/infinito:** não há parâmetro de ponto flutuante no módulo; não aplicável ao código mostrado.
- **Dia/hora inválidos:** não há parâmetro de data/h