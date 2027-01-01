## Auditoria de `src/dialogue.c` (BBB 2002)

### (A) Correções seguras implementáveis já

| # | Função | Linha aprox. | Cenário que quebra | Correção mínima (C) |
|---|--------|--------------|---------------------|----------------------|
| 1 | `dialogue_say` | 73 | `speaker < 0` ou `speaker >= GAME_MAX_PARTICIPANTS`. Bolha criada com speaker inválido ocupa slot, nunca renderizada, desperdiça capacidade e pode vazar para código futuro que use `b->speaker`. | ```c\nbool dialogue_say(int speaker, int string_id, float seconds)\n{\n    if (speaker < 0 || speaker >= GAME_MAX_PARTICIPANTS)\n        return false;\n    return append_bubble(speaker, -1, -1, string_id, seconds);\n}\n``` |
| 2 | `dialogue_interact` | 78 | `speaker` ou `target` (quando `target != -1`) fora de `[0, GAME_MAX_PARTICIPANTS-1]`. Bolhas com índices inválidos são inseridas; a bolha de resposta usa `target` como speaker, propagando o índice inválido. | ```c\nbool dialogue_interact(int speaker, int target, int action, bool accepted)\n{\n    if (speaker < 0 || speaker >= GAME_MAX_PARTICIPANTS)\n        return false;\n    if (target != -1 && (target < 0 || target >= GAME_MAX_PARTICIPANTS))\n        return false;\n    if (action < 380 || action > 392)\n        return false;\n    /* resto inalterado */\n}\n``` |
| 3 | `append_bubble` | 48 | Chamadores (atuais ou futuros) passam `speaker`/`target` inválidos. A função aceita e armazena, poluindo o buffer. | ```c\nstatic bool append_bubble(int speaker, int target, int action, int string_id,\n                          float seconds)\n{\n    if (speaker < 0 || speaker >= GAME_MAX_PARTICIPANTS)\n        return false;\n    if (target != -1 && (target < 0 || target >= GAME_MAX_PARTICIPANTS))\n        return false;\n    /* resto inalterado */\n}\n``` |
| 4 | `dialogue_interact` | 85 | `talk_string(action)` retorna `NULL` ou string vazia → função retorna `false` **após** já ter validado `action` no range 380‑392. Correto, mas a validação de `speaker`/`target` deve vir **antes** para evitar trabalho desnecessário. | Mover as validações de `speaker`/`target` para o topo da função (como no item 2). |
| 5 | `dialogue_render` | 119 | `game_get_state()` retorna `NULL` → `gs` é `NULL`. O código já testa `gs` no `if`, então **não há bug real**; apenas confirmação de que a proteção existe. Nenhuma alteração necessária. |

---

### (B) Hipóteses sem evidência no código fornecido

| # | Hipótese | Por que não há evidência |
|---|----------|---------------------------|
| 1 | `talk_pick_group()` retorna grupo inválido para `talk_select_frame()` | `group_for` usa o retorno diretamente; não há como saber o contrato de `talk_select_frame` sem ver `talk.c`. |
| 2 | `DIALOGUE_MAX_BUBBLES == 0` causa `memmove` com tamanho `SIZE_MAX` | Constante não definida aqui; assumir valor inválido seria especulação. |
| 3 | `talk_string` retorna string não terminada em `\0` | `snprintf` com `%s` espera terminação; se a biblioteca violar isso, o bug está em `talk.c`. |
| 4 | `font_measure_text` ou `window_draw_rect` estouram `int` com textos gigantes | Clamping posterior limita coordenadas; overflow de medição não demonstrado. |
| 5 | `dt` NaN/Inf em `dialogue_update` corrompe `remaining` | `dt <= 0.0f` falha para NaN, bolha removida no mesmo frame; comportamento seguro. |
| 6 | `g_speaker_group` acessado fora dos limites em `group_for` | Índice validado com `GAME_MAX_PARTICIPANTS`; array tem esse tamanho. |
| 7 | `dialogue_init` falha em `talk_init` deixa módulo em estado inconsistente | `g_bubbles` e `g_speaker_group` já zerados; `dialogue_clear` limpa tudo no shutdown. |

---

**Nota**: Todas as correções em (A) apenas **recusam entrada impossível** (índices fora dos 12 slots, `NULL` de `talk_string` já tratado), sem alterar regras válidas do jogo.