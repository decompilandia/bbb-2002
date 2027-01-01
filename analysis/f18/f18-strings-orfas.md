# Relatório — Verificação de Strings Órfãs (Frente 17)

## Conclusão
**Nenhum bug concreto identificado nos trechos fornecidos.**  
A análise `f17-strings-orfas.md` refere-se a uma `STRING_TABLE` e APIs `string_get`/`string_count`/`string_has` que **não aparecem nos headers atuais** (`hud.h`, `daycycle.h`). Os únicos símbolos que retornam `const char*` nos headers fornecidos são:

- `hud_day_name(int weekday)` — `hud.h:48`
- `hud_need_label(int row)` — `hud.h:49`
- `hud_status_label(bool paused)` — `hud.h:50`
- `daycycle_get_event_name(DaycycleEvent event)` — `daycycle.h:38`

Não há evidência, nos arquivos acima, de tabela de strings embutida nem de IDs numéricos (0, 20–24, 30–34, etc.) sendo usados. Portanto, não é possível citar `arquivo:linha` de código real que deixe strings órfãs ou que falhe ao ligar a tabela.

> (inferência) A `STRING_TABLE` e o módulo `strings.h`/`strings.c` provavelmente existem em arquivos **não incluídos no recorte** (ex.: `src/strings.h`, `src/strings.c`). Sem eles, a verificação é inconclusiva.

---

## Selftest de Regressão (apenas APIs visíveis nos headers fornecidos)

```c
/* selftest_strings_regressao.c */
#include <string.h>
#include <stdbool.h>
#include "hud.h"
#include "daycycle.h"

#define ASSERT(cond, msg) do { if (!(cond)) { failures++; printf("FAIL: %s\n", msg); } } while (0)
#define ASSERT_STR_NE_NULL(ptr, msg) ASSERT((ptr) != NULL && (ptr)[0] != '\0', msg)

int strings_regressao_selftest(void)
{
    int failures = 0;

    /* hud_day_name: 0..6 devem retornar strings não-vazias */
    for (int w = 0; w < 7; w++) {
        const char *s = hud_day_name(w);
        char msg[64];
        snprintf(msg, sizeof(msg), "hud_day_name(%d) non-empty", w);
        ASSERT_STR_NE_NULL(s, msg);
    }

    /* hud_need_label: linhas 0..3 (fome, sono, higiene, social) */
    for (int r = 0; r < 4; r++) {
        const char *s = hud_need_label(r);
        char msg[64];
        snprintf(msg, sizeof(msg), "hud_need_label(%d) non-empty", r);
        ASSERT_STR_NE_NULL(s, msg);
    }

    /* hud_status_label: paused=true/false */
    ASSERT_STR_NE_NULL(hud_status_label(true),  "hud_status_label(true) non-empty");
    ASSERT_STR_NE_NULL(hud_status_label(false), "hud_status_label(false) non-empty");

    /* daycycle_get_event_name: todos os enum definidos no header */
    for (int e = 0; e < DAYCYCLE_EVENT_COUNT; e++) {
        const char *s = daycycle_get_event_name((DaycycleEvent)e);
        char msg[64];
        snprintf(msg, sizeof(msg), "daycycle_get_event_name(%d) non-empty", e);
        ASSERT_STR_NE_NULL(s, msg);
    }

    printf("strings_regressao_selftest: %d falha(s)\n", failures);
    return failures;
}
```

**Compilação** (compatível com o comando do projeto):
```bash
gcc -DBBB_SDL_STUB -std=c11 -I src -o /tmp/selftest_strings src/hud.c src/daycycle.c selftest_strings_regressao.c -lm -ldl
/tmp/selftest_strings
```

**Critério de PASS**: `strings_regressao_selftest()` retorna `0`.