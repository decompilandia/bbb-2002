# Relatório de Integração: `relations_status` (BBB 2002)

## 1. API Pública Exata do Módulo (`relations_status.h`)

Baseado *apenas* no código embutido fornecido (implantação e uso no `selftest`). Tipos `Relations`, `RELATIONS_MAX_PARTICIPANTS`, thresholds e funções de estado (`relations_reset`, `relations_get_affinity`, etc.) são **dependências externas** (provavelmente `relations.h`).

```c
#ifndef RELATIONS_STATUS_H
#define RELATIONS_STATUS_H

#include "relations.h" /* Para struct Relations */

/* Limiares (valores observados no selftest) */
#define RELATIONS_APAIXONADO_THRESHOLD 75
#define RELATIONS_BRIGADOS_THRESHOLD   -50

/* IDs de String (originais DAT/STBL) */
#define STR_ID_APAIXONADO_MASC  455 /* "Apaixonado" */
#define STR_ID_APAIXONADO_FEM   456 /* "Apaixonada" */
#define STR_ID_BRIGADOS         458 /* "Voces estao brigados" */
#define STR_ID_REL_GENERICO     457 /* "Relacionamento: %d" */

/* API Principal: Retorna ID de string para par (a, b) */
/* Versão canônica (3 args: a, b, subject_female) */
int relations_pair_string_id3(int a, int b, bool subject_female);
/* Versão compatível (2 args: assume subject_female=false) */
int relations_pair_string_id2(int a, int b);

/* Aliases de nomenclatura legada/alternativa (chamam _id3/_id2) */
int relations_get_pair_string_id3(int a, int b, bool subject_female);
int relations_get_pair_string_id2(int a, int b);
int relations_pair_status_string_id3(int a, int b, bool subject_female);
int relations_pair_status_string_id2(int a, int b);
int relations_status_string_id3(int a, int b, bool subject_female);
int relations_status_string_id2(int a, int b);

/* API com Estado Explícito (para snapshots/simulação) */
int relations_pair_string_id_state(const Relations *state, int a, int b, bool subject_female);
int relations_status_string_id_state(const Relations *state, int a, int b, bool subject_female);

/* Função base (afinidade bruta -> ID string) */
int relations_pair_string_id_for_affinity(int affinity, bool subject_female);

/* Selftest embutido */
int relations_status_selftest(void);

/* Macros de conveniência (definidas no header original para overload argc) */
#define relations_pair_string_id(a, b, ...) \
        relations_pair_string_id3(a, b, __VA_ARGS__)
#define relations_status_string_id(a, b, ...) \
        relations_status_string_id3(a, b, __VA_ARGS__)
#define relations_get_pair_string_id(a, b, ...) \
        relations_get_pair_string_id3(a, b, __VA_ARGS__)
#define relations_pair_status_string_id(a, b, ...) \
        relations_pair_status_string_id3(a, b, __VA_ARGS__)

#endif
```

---

## 2. Onde Ligar no Jogo Real (Arquivo e Função Chamadora Prováveis)

**Regra:** Só strings/constantes originais (455, 456, 458, thresholds). Marcação **(inferência)** onde o código original não está presente.

| Contexto Exibição | Arquivo Provável | Função/Contexto Chamador | Ação de Ligação |
| :--- | :--- | :--- | :--- |
| **Painel Relacionamentos (HUD/Menu)** | `hud.c` ou `menu.c` | `hud_draw_relationship_panel()` / `menu_render_relations_tab()` | No loop de pares `(i, j)`, chamar `relations_pair_string_id(i, j, participant_female)` e passar ID para rotina de texto (ex: `text_draw_string_id`). |
| **Diálogo Interação / Speech Bubble** | `simulation.c` / `autonomy.c` | `sim_process_social_interaction()` / `autonomy_pick_interaction()` | Ao iniciar/encerrar interação romântica/briga, chamar `relations_pair_string_id(a, b, speaker_female)` para setar `current_dialog_string_id`. |
| **Notificação Evento "Começaram a namorar/brigaram"** | `simulation.c` | `sim_check_relationship_thresholds()` (inferência: função que monitora delta de afinidade) | Ao detectar cruzamento de `>=75` ou `<=-50`, chamar `relations_pair_string_id_for_affinity(new_aff, female)` para log/toast. |
| **Render Casa / Retrato Status** | `house_render.c` | `house_render_portrait_status()` | Para retrato do sim ativo, chamar `relations_pair_string_id(active_id, target_id, active_female)` para tooltip/status icon. |

**Strings Originais Referenciadas (DAT/STBL):**
*   `455`: "Apaixonado" (Masc)
*   `456`: "Apaixonada" (Fem)
*   `458`: "Voces estao brigados"
*   `457`: "Relacionamento: %d" (Fallback genérico)

---

## 3. Patch Mínimo Sugerido (C, gnu99, compat `-DBBB_SDL_STUB`)

Adicionar em **`hud.c`** (exemplo painel) e **`simulation.c`** (exemplo evento). Assume existência de `text_draw_string_id(int id, int x, int y)` e `sim_get_participant_gender(int id) -> bool`.

```c
/* --- hud.c: Inside hud_draw_relationship_panel() loop --- */
/* SUBSTITUI hardcoded string logic ou chamadas antigas */
void hud_draw_relationship_panel(void) {
    /* ... setup ... */
    for (int i = 0; i < RELATIONS_MAX_PARTICIPANTS; ++i) {
        for (int j = i + 1; j < RELATIONS_MAX_PARTICIPANTS; ++j) {
            if (!relations_status_index_valid(i) || !relations_status_index_valid(j)) continue;
            
            bool female = sim_get_participant_gender(i); /* Quem "fala" o status */
            int str_id = relations_pair_string_id(i, j, female); /* Macro resolve _id3/_id2 */
            
            if (str_id != 0) {
                /* Coordenadas Y baseadas no layout original do painel */
                text_draw_string_id(str_id, PANEL_X_OFFSET, PANEL_Y_START + (line++ * LINE_H));
            }
        }
    }
}

/* --- simulation.c: Inside sim_check_relationship_thresholds() (inferência) --- */
/* CHAMADO quando affinity muda (ex: em sim_modify_affinity) */
void sim_check_relationship_thresholds(int a, int b, int new_affinity) {
    static int last_affinity[RELATIONS_MAX_PARTICIPANTS][RELATIONS_MAX_PARTICIPANTS];
    int old = last_affinity[a][b];
    last_affinity[a][b] = new_affinity;

    bool female = sim_get_participant_gender(a);
    int str_id = 0;

    /* Cruzou para Apaixonado (75) vindo de baixo */
    if (old < RELATIONS_APAIXONADO_THRESHOLD && new_affinity >= RELATIONS_APAIXONADO_THRESHOLD) {
        str_id = relations_pair_string_id_for_affinity(new_affinity, female); /* 455 ou 456 */
    }
    /* Cruzou para Brigados (-50) vindo de cima */
    else if (old > RELATIONS_BRIGADOS_THRESHOLD && new_affinity <= RELATIONS_BRIGADOS_THRESHOLD) {
        str_id = relations_pair_string_id_for_affinity(new_affinity, female); /* 458 */
    }

    if (str_id != 0) {
        /* Enfileira toast/evento original (ex: event_queue_toast(str_id)) */
        event_queue_relationship_toast(a, b, str_id); 
    }
}
```

**Nota Compatibilidade:** Não usa SDL diretamente. `text_draw_string_id` e `event_queue_relationship_toast` são wrappers do engine original. Compila com `-DBBB_SDL_STUB` pois não inclui headers SDL.

---

## 4. Asserts de Selftest Nomeados (Prova de Ligação)

Mapeamento direto dos `if (cond) failures++` do `relations_status_selftest` para nomes descritivos. **Executar `relations_status_selftest()` valida a ligação completa.**

| Nome do Assert (Lógico) | Condição Testada | Esperado | Origem no Código |
| :--- | :--- | :--- | :--- |
| `ASSERT_APAIXONADO_MASC_THRESHOLD` | `relations_pair_string_id(0,1,false) == 455` | `affinity=90` | Linha `if (relations_pair_string_id(0, 1, false) != 455)` |
| `ASSERT_APAIXONADO_FEM_THRESHOLD` | `relations_pair_string_id(0,1,true) == 456` | `affinity=90` | Linha `if (relations_pair_string_id(0, 1, true) != 456)` |
| `ASSERT_BRIGADOS_THRESHOLD` | `relations_pair_string_id(0,1,false) == 458` | `affinity=-75` | Linha `if (relations_pair_string_id(0, 1, false) != 458)` |
| `ASSERT_GENERICO_MID_RANGE` | `relations_pair_string_id(0,1,false) == 457` | `affinity=10` | Linha `if (relations_pair_string_id(0, 1, false) != 457)` |
| `ASSERT_APAIXONADO_EXACT_75_MASC` | `relations_pair_string_id(0,1) == 455` | `affinity=75` (macro 2 args) | Linha `if (relations_pair_string_id(0, 1) != 455)` |
| `ASSERT_APAIXONADO_EXACT_75_FEM` | `relations_pair_string_id(0,1,true) == 456` | `affinity=75` | Linha `if (relations_pair_string_id(0, 1, true) != 456)` |
| `ASSERT_STATUS_ALIAS_APAIXONADO` | `relations_status_string_id(0,1,false) == 455` | `affinity=75` | Linha `if (relations_status_string_id(0, 1, false) != 455)` |
| `ASSERT_BRIGADOS_EXACT_N50` | `relations_pair_string_id(0,1,false) == 458` | `affinity=-50` | Linha `if (relations_pair_string_id(0, 1, false) != 458)` |
| `ASSERT_BOUNDARY_74_GENERIC` | `relations_pair_string_id_for_affinity(74,false) == 457` | Limiar inferior | Linha `if (relations_pair_string_id_for_affinity(74, false) != 457)` |
| `ASSERT_BOUNDARY_75_FEM` | `relations_pair_string_id_for_affinity(75,true) == 456` | Limiar exato | Linha `if (relations_pair_string_id_for_affinity(75, true) != 456)` |
| `ASSERT_BOUNDARY_N49_GENERIC` | `relations_pair_string_id_for_affinity(-49,false) == 457` | Limiar superior brigados | Linha `if (relations_pair_string_id_for_affinity(-49, false) != 457)` |
| `ASSERT_BOUNDARY_N50_BRIGADOS` | `relations_pair_string_id_for_affinity(-50,false) == 458` | Limiar exato brigados | Linha `if (relations_pair_string_id_for_affinity(-50, false) != 458)` |
| `ASSERT_INVALID_INDEX_NEG` | `relations_pair_string_id3(-1,1,false) == 0` | Validação índice | Linha `if (relations_pair_string_id3(-1, 1, false) != 0)` |
| `ASSERT_INVALID_INDEX_MAX` | `relations_pair_string_id3(0,MAX,false) == 0` | Validação índice | Linha `if (relations_pair_string_id3(0, MAX, false) != 0)` |
| `ASSERT_INVALID_SAME_ID` | `relations_pair_string_id3(0,0,false) == 0` | Validação a!=b | Linha `if (relations_pair_string_id3(0, 0, false) != 0)` |
| `ASSERT_NULL_STATE` | `relations_pair_string_id_state(NULL,0,1,false) == 0` | Validação ponteiro | Linha `if (relations_pair_string_id_state(NULL, 0, 1, false) != 0)` |
| `ASSERT_STATE_SNAPSHOT_FEM` | `relations_pair_string_id_state(state,0,1,true) == 456` | Estado explícito | Bloco `state->affinity[0][1]=75` + check 456 |
| `ASSERT_STATE_SNAPSHOT_MASC` | `relations_status_string_id_state(state,0,1,false) == 455` | Estado explícito | Bloco `state->affinity[0][1]=75` + check 455 |
| `ASSERT_ALIAS_GET_PAIR` | `relations_get_pair_string_id(0,1,false) == relations_pair_string_id(0,1,false)` | Consistência alias | Linha `if (relations_get_pair_string_id(...) != relations_pair_string_id(...))` |
| `ASSERT_ALIAS_PAIR_STATUS` | `relations_pair_status_string_id(0,1,false) == relations_pair_string_id(0,1,false)` | Consistência alias | Linha `if (relations_pair_status_string_id(...) != relations_pair_string_id(...))` |

**Critério de Sucesso:** `relations_status_selftest()` retorna `0` (printa `PASS`). Qualquer falha > 0 indica quebra de contrato da API (thresholds, gender, validação, aliases).