# Relatório — Frente 17: `confessionario-tela`

## 1. Verificação contra código ATUAL

**Arquivos fornecidos:** apenas headers (`confessional.h`, `diary.h`).  
**Implementações (`.c`) não foram fornecidas** no contexto — logo não há como citar `arquivo:linha` de bug/lacuna concreta no código executável.

> **Conclusão:** sem `.c` no contexto, **não há bug concreto para corrigir**. O que existe são as assinaturas públicas e o contrato descrito na análise (que bate com os headers).

## 2. Selftest de regressão (compilável, C11, só APIs dos headers)

```c
/* selftest_confessional.c — regressão da Frente 17 */
#include "confessional.h"
#include "diary.h"
#include "menu.h"
#include <assert.h>
#include <stdbool.h>
#include <string.h>

static int g_failures = 0;
#define ASSERT(cond, msg) \
    do { if (!(cond)) { ++g_failures; } } while (0)

int confessional_selftest(void)
{
    g_failures = 0;

    /* 1. CONSTANTE exposta no header */
    ASSERT(CONFESSIONAL_STRING_ID == 413, "CONFESSIONAL_STRING_ID deve ser 413");

    /* 2. confessional_text_for_action: ID correto retorna ponteiro não-nulo */
    const char *txt = confessional_text_for_action(CONFESSIONAL_STRING_ID);
    ASSERT(txt != NULL, "confessional_text_for_action(413) != NULL");

    /* 3. ID errado retorna NULL */
    ASSERT(confessional_text_for_action(CONFESSIONAL_STRING_ID - 1) == NULL,
           "confessional_text_for_action(412) == NULL");
    ASSERT(confessional_text_for_action(CONFESSIONAL_STRING_ID + 1) == NULL,
           "confessional_text_for_action(414) == NULL");

    /* 4. Texto retornado é idêntico ao do menu (mesmo ponteiro ou conteúdo) */
    const char *menu_txt = menu_get_string(CONFESSIONAL_STRING_ID);
    ASSERT(txt == menu_txt || (txt && menu_txt && strcmp(txt, menu_txt) == 0),
           "confessional_text_for_action(413) == menu_get_string(413)");

    /* 5. confessional_record com dados válidos retorna true (diary_add bem-sucedido) */
    diary_clear(); /* garante estado limpo */
    int before = diary_count_for(1);
    bool ok = confessional_record(1, 1, 8, 50);
    ASSERT(ok == true, "confessional_record(1,1,8,50) == true");
    int after = diary_count_for(1);
    ASSERT(after == before + 1, "diary_count_for(1) incrementou em 1");

    /* 6. Entrada gravada tem campos esperados */
    const DiaryEntry *e = diary_last_for(1);
    ASSERT(e != NULL, "diary_last_for(1) != NULL");
    ASSERT(e->participant_id == 1, "participant_id == 1");
    ASSERT(e->day == 1, "day == 1");
    ASSERT(e->hour == 8, "hour == 8");
    ASSERT(e->mood == 50, "mood == 50");
    ASSERT(e->text[0] != '\0', "text não vazio");
    ASSERT(strcmp(e->text, txt) == 0, "text igual à STRING 413");

    /* 7. confessional_record com ID inexistente (simulado via diary_add direto não se aplica;
     * a função só usa CONFESSIONAL_STRING_ID internamente; teste de sanidade extra) */
    before = diary_count_for(2);
    ok = confessional_record(2, 2, 12, 30);
    ASSERT(ok == true, "confessional_record segundo participante == true");
    after = diary_count_for(2);
    ASSERT(after == before + 1, "diary_count_for(2) incrementou em 1");

    return g_failures;
}
```

## 3. Como compilar/rodar no repo

```bash
gcc -DBBB_SDL_STUB -std=c11 -Isrc \
    src/confessional.c src/diary.c src/menu.c \
    selftest_confessional.c -o /tmp/confessional_test -lm -ldl
/tmp/confessional_test && echo "PASS" || echo "FAIL"
```

> **Nota:** se `menu_get_string(413)` retornar `NULL` ou string vazía no DAT atual, o teste 5/6 falhará — isso seria **bug de dados (DAT)**, não de código. O selftest expõe isso imediatamente.