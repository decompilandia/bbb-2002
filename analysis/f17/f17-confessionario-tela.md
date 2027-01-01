# Relatório — Frente 17: módulo `confessional`

## 1. API pública exata observada no trecho embutido

Não há `struct` exposta no trecho fornecido; apenas constante/funções.

| Símbodo | Assinatura / forma | Observação |
|---|---|---|
| `CONFESSIONAL_STRING_ID` | macro/constante inteira | Usada como ID da ação/string; no foco desta frente corresponde à STRING 413 (inferência). |
| `confessional_text_for_action` | `const char *confessional_text_for_action(int action_id);` | Retorna `NULL` se `action_id != CONFESSIONAL_STRING_ID`; caso contrário retorna `menu_get_string(CONFESSIONAL_STRING_ID)`. |
| `confessional_record` | `bool confessional_record(int participant_id, int day, int hour, int mood);` | Obtém o texto via `confessional_text_for_action(CONFESSIONAL_STRING_ID)`; retorna `false` se texto ausente/vazio; caso contrário chama `diary_add(participant_id, day, hour, mood, text)`. |

Dependências diretas: `menu.h` (`menu_get_string`) e `diary.h` (`diary_add`).

## 2. Onde ligar no jogo real (inferências marcadas)

Arquivos prováveis, sem inventar textos/mecânicas além da STRING 413 e das APIs existentes:

- `menu.c`: fonte do texto, via `menu_get_string(CONFESSIONAL_STRING_ID)`; ponto natural para abrir/fechar a tela do confessionário e obter o corpo exibido.
- `house_render.c` (inferência): renderização da sala/tela do confessionário; entrada da tela deve buscar o texto com `confessional_text_for_action(CONFESSIONAL_STRING_ID)`.
- `hud.c` (inferência): exibição do texto da STRING 413 durante a tela, se o HUD for o responsável por desenhar caixas de diálogo.
- `simulation.c` ou `autonomy.c` (inferência): resolução da ação diária do participante; saída/confirmacão da tela deve chamar `confessional_record(participant_id, day, hour, mood)`.
- `game.c` / `main.c` (inferência): transições de estado da tela, se o fluxo for controlado por máquina de estados global.

Fluxo sugerido, sem inventar mecânica nova: **entrada** obtém/exibe o texto; **saída/confirmacão** grava no diário. Se o texto for vazio, `confessional_record` já retorna `false`, sem fallback inventado.

## 3. Patch mínimo sugerido em C (gnu99, compatível com `-DBBB_SDL_STUB`)

```c
#include "confessional.h"

/* Entrada da tela do confessionario: apenas obtem o texto existente. */
const char *confessional_screen_text(void)
{
    return confessional_text_for_action(CONFESSIONAL_STRING_ID);
}

/* Saida/confirmacao da tela: grava no diario usando a STRING 413. */
bool confessional_screen_commit(int participant_id, int day, int hour, int mood)
{
    return confessional_record(participant_id, day, hour, mood);
}
```

Uso inferido no ponto de fluxo real:

```c
/* ao entrar na tela */
const char *text = confessional_screen_text();
if (text != NULL && text[0] != '\0') {
    /* exibir text usando a rotina existente de UI; nao inventar texto */
}

/* ao sair/confirmar */
confessional_screen_commit(participant_id, current_day, current_hour, participant_mood);
```

O patch não chama DirectDraw diretamente; portanto não quebra `-DBBB_SDL_STUB`.

## 4. Asserts de selftest nomeados para provar a ligação

```c
/* selftest_confessional_string_413_not_null */
ASSERT(confessional_text_for_action(CONFESSIONAL_STRING_ID) != NULL);

/* selftest_confessional_wrong_action_returns_null */
ASSERT(confessional_text_for_action(CONFESSIONAL_STRING_ID - 1) == NULL);

/* selftest_confessional_text_matches_menu_string_413 */
ASSERT(confessional_text_for_action(CONFESSIONAL_STRING_ID) ==
       menu_get_string(CONFESSIONAL_STRING_ID));

/* selftest_confessional_record_returns_true_for_string_413 */
ASSERT(confessional_record(1, 1, 8, 50) == true);

/* selftest_confessional_record_creates_diary_entry */
/* inferencia: depende de API de contagem/consulta existente em diary.c */
ASSERT(diary_count_for_participant(1) == previous_diary_count + 1);
```