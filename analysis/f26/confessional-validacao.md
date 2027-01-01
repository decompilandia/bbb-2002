# Relatório de Auditoria de Validação: `src/confessional.c`

## 1. Entradas Aceitas Sem Validação

O módulo expõe duas funções públicas (`confessional_text_for_action`, `confessional_record`) que recebem parâmetros inteiros e os repassam para dependências externas (`menu_get_string`, `diary_add`) sem verificações de integridade.

| Função | Parâmetro | Problema | Detalhe no Código |
| :--- | :--- | :--- | :--- |
| `confessional_text_for_action` | `action_id` | **ID fora do domínio esperado / Valores negativos** | Apenas compara `action_id != CONFESSIONAL_STRING_ID`. Aceita qualquer `int` (negativo, > 12, `INT_MAX`) desde que seja igual à constante. Não valida se `action_id` é um índice válido para `menu_get_string`. |
| `confessional_record` | `participant_id` | **ID fora dos 12 slots (inferência)** | Repassado diretamente para `diary_add`. Não há checagem `0 <= participant_id < 12` (ou limite definido em `diary.h`). |
| `confessional_record` | `day` | **Dia inválido / Negativo / Overflow** | Repassado diretamente para `diary_add`. Não há validação de range (ex: `1..366`, `>=0`). |
| `confessional_record` | `hour` | **Hora inválida / Negativa / Overflow** | Repassado diretamente para `diary_add`. Não há validação de range (ex: `0..23`). |
| `confessional_record` | `mood` | **Valor fora de faixa / Negativo** | Repassado diretamente para `diary_add`. Não há validação de enum/range esperado. |
| `confessional_text_for_action` | `action_id` (uso interno) | **Uso incorreto do argumento** | Chama `menu_get_string(CONFESSIONAL_STRING_ID)` ignorando o `action_id` validado na linha anterior. Se a intenção era suportar múltiplas ações, há bug lógico; se não, a assinatura da função é enganosa. |

**Observações sobre tipos:** Parâmetros são `int`. `NaN`/`Infinito` não se aplicam a inteiros em C. Tamanhos negativos não aparecem explicitamente (não há `size_t`/`len`), mas valores negativos nos campos `day`, `hour`, `mood`, `participant_id` são aceitos.

---

## 2. Bugs Concretos, Cenários de Gatilho e Correções Mínimas

### Bug 1: `confessional_text_for_action` ignora `action_id` válido na chamada a `menu_get_string`
**Cenário de Gatilho:** Sistema expandido para suportar múltiplas strings de confessional (ex: `CONFESSIONAL_STRING_ID`, `CONFESSIONAL_STRING_ID_2`). Chamada `confessional_text_for_action(CONFESSIONAL_STRING_ID_2)` retorna `NULL` na validação `if (action_id != CONFESSIONAL_STRING_ID)` (comportamento atual correto para ID desconhecido), **MAS** se a validação for alterada para aceitar range, a função buscará a string errada (sempre `CONFESSIONAL_STRING_ID`).
**Correção Mínima:** Usar o argumento validado na chamada à dependência.

```c
const char *confessional_text_for_action(int action_id)
{
    if (action_id != CONFESSIONAL_STRING_ID)
        return NULL;
    /* Correção: passar action_id em vez da constante hardcoded */
    return menu_get_string(action_id);
}
```

### Bug 2: `confessional_record` repassa parâmetros brutos para `diary_add` sem validação de domínio
**Cenário de Gatilho:** Chamada `confessional_record(-1, -1, 25, 999, ...)` (IDs negativos, hora 25, mood arbitrário). `diary_add` recebe lixo, podendo corromper índice de array (se `participant_id` indexa vetor de 12 slots), estourar buffer de dia/hora ou persistir estado inválido.
**Correção Mínima:** Validar ranges antes de chamar `diary_add`. *Limites assumidos baseados no prompt "12 slots" e ranges calendário padrão (inferência).*

```c
bool confessional_record(int participant_id, int day, int hour, int mood)
{
    const char *text = confessional_text_for_action(CONFESSIONAL_STRING_ID);
    if (text == NULL || text[0] == '\0')
        return false;

    /* Correção: Validação de entrada mínima */
    if (participant_id < 0 || participant_id >= 12) return false; /* 12 slots */
    if (day < 1 || day > 366) return false;                       /* Dia do ano */
    if (hour < 0 || hour > 23) return false;                      /* Hora 0-23 */
    if (mood < 0 || mood > 10) return false;                      /* Ex: escala 0-10 (inferência) */

    return diary_add(participant_id, day, hour, mood, text);
}
```

### Bug 3: `confessional_text_for_action` não valida retorno de `menu_get_string` antes de retornar
**Cenário de Gatilho:** `menu_get_string(CONFESSIONAL_STRING_ID)` retorna `NULL` (string não cadastrada no menu). `confessional_text_for_action` propaga `NULL`. `confessional_record` trata corretamente (`if (text == NULL)`), mas a responsabilidade de "string vazia/inexistente" fica difusa.
**Correção Mínima:** Centralizar checagem de string vazia/NULL na camada de acesso ao menu (opcional, mas melhora robustez). *Não estritamente necessário pois `confessional_record` já trata, mas documentado para completude.*

---

## 3. Teste Headless `--selftest`

Código pronto para colar no final de `confessional.c` (ou arquivo de teste vinculado). Requer `assert.h`, `stdbool.h`. Assume `diary_add` retorna `bool` e `menu_get_string` pode ser mockado ou testado via integração real.

```c
#ifdef CONFESSIONAL_SELFTEST
#include <assert.h>
#include <stdio.h>

/* Mocks mínimos para isolar o módulo (substituir por mocks reais se necessário) */
static int g_mock_participant = -1, g_mock_day = -1, g_mock_hour = -1, g_mock_mood = -1;
static const char *g_mock_text = NULL;
static bool g_diary_add_called = false;

bool diary_add(int p, int d, int h, int m, const char *t) {
    g_mock_participant = p; g_mock_day = d; g_mock_hour = h; g_mock_mood = m; g_mock_text = t;
    g_diary_add_called = true;
    return true; /* Sucesso simulado */
}

const char *menu_get_string(int id) {
    if (id == CONFESSIONAL_STRING_ID) return "Texto valido do menu";
    return NULL;
}

void confessional_selftest(void) {
    printf("[confessional] Iniciando selftest...\n");

    /* Teste 1: action_id invalido retorna NULL */
    assert(confessional_text_for_action(CONFESSIONAL_STRING_ID + 1) == NULL);
    assert(confessional_text_for_action(-1) == NULL);
    printf("  [OK] action_id invalido -> NULL\n");

    /* Teste 2: action_id valido retorna string do menu */
    assert(confessional_text_for_action(CONFESSIONAL_STRING_ID) != NULL);
    assert(confessional_text_for_action(CONFESSIONAL_STRING_ID)[0] != '\0');
    printf("  [OK] action_id valido -> string nao vazia\n");

    /* Teste 3: participant_id fora dos 12 slots falha */
    g_diary_add_called = false;
    assert(confessional_record(12, 1, 10, 5) == false); /* Limite superior */
    assert(g_diary_add_called == false);
    g_diary_add_called = false;
    assert(confessional_record(-1, 1, 10, 5) == false); /* Negativo */
    assert(g_diary_add_called == false);
    printf("  [OK] participant_id invalido (negativo/>=12) -> false sem chamar diary_add\n");

    /* Teste 4: day invalido falha */
    g_diary_add_called = false;
    assert(confessional_record(0, 0, 10, 5) == false);   /* day < 1 */
    assert(confessional_record(0, 367, 10, 5) == false); /* day > 366 */
    assert(g_diary_add_called == false);
    printf("  [OK] day invalido (0, 367) -> false sem chamar diary_add\n");

    /* Teste 5: hour invalido falha */
    g_diary_add_called = false;
    assert(confessional_record(0, 1, -1, 5) == false);  /* hour < 0 */
    assert(confessional_record(0, 1, 24, 5) == false);  /* hour > 23 */
    assert(g_diary_add_called == false);
    printf("  [OK] hour invalido (-1, 24) -> false sem chamar diary_add\n");

    /* Teste 6: mood invalido falha (assumindo range 0-10) */
    g_diary_add_called = false;
    assert(confessional_record(0, 1, 10, -1) == false);
    assert(confessional_record(0, 1, 10, 11) == false);
    assert(g_diary_add_called == false);
    printf("  [OK] mood invalido (-1, 11) -> false sem chamar diary_add\n");

    /* Teste 7: Sucesso com parametros validos */
    g_diary_add_called = false;
    assert(confessional_record(5, 100, 14, 7) == true);
    assert(g_diary_add_called == true);
    assert(g_mock_participant == 5);
    assert(g_mock_day == 100);
    assert(g_mock_hour == 14);
    assert(g_mock_mood == 7);
    assert(g_mock_text != NULL);
    printf("  [OK] Parametros validos -> true e diary_add chamado corretamente\n");

    /* Teste 8: menu_get_string retorna NULL -> falha */
    /* Requer mock temporario de menu_get_string para retornar NULL no ID valido */
    /* Se nao for possivel mockar, este teste e pulado em build estatico. */
    printf("  [INFO] Teste de menu_get_string NULL pulado (requer mock dinamico).\n");

    printf("[confessional] Selftest concluido com sucesso.\n");
}
#endif /* CONFESSIONAL_SELFTEST */
```

### Instruções de Compilação do Teste
Compilar `confessional.c` com `-DCONFESSIONAL_SELFTEST -DCONFESSIONAL_STRING_ID=1` (ou valor real) e linkar com `diary.o`/`menu.o` (ou fornecer os mocks acima). Executar o binário resultante. O teste valida que **todas** as correções de validação (Bug 2) bloqueiam chamadas a `diary_add` e que o fluxo feliz persiste.