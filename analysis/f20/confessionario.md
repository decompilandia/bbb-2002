# Auditoria: Confessional / Diário

## Evidências (funções/linhas do snippet)

- `confessional_text_for_action` (linhas 5–10): só retorna string quando `action_id == CONFESSIONAL_STRING_ID`; caso contrário retorna `NULL`. Chama `menu_get_string(CONFESSIONAL_STRING_ID)` com ID fixo.
- `confessional_record` (linhas 12–18): obtém texto sempre via `confessional_text_for_action(CONFESSIONAL_STRING_ID)`; valida `NULL`/vazio; delega para `diary_add(participant_id, day, hour, mood, text)`.

## Gaps ordenados por impacto jogável

1. **Alto — texto não contextualizado** (inferência): a confissão é sempre a mesma string, independente de participante, humor, dia/hora ou ação. Jogador percebe repetição e perda de imersão.
2. **Alto — `action_id` inútil** (inferência): o parâmetro não seleciona conteúdo; não há suporte a múltiplas ações/confissões.
3. **Médio — falta validação de entrada** (inferência): `participant_id`, `day`, `hour`, `mood` não são verificados; podem gerar entradas inválidas no diário.
4. **Médio — sem controle de duplicata/limite** (inferência): chamadas repetidas podem spammar o diário sem deduplicação ou cap.
5. **Baixo — risco de buffer estático** (inferência): se `menu_get_string` retornar ponteiro para buffer reutilizável, o texto pode ser sobrescrito antes do uso por `diary_add`.
6. **Baixo — sem efeito colateral/disparo** (inferência): não há notificação de UI, atualização de humor ou evento de jogo após gravar.

## Patch C mínimo (pronto para aplicar)

```c
#include "confessional.h"
#include "diary.h"
#include "menu.h"

const char *confessional_text_for_action(int action_id)
{
    if (action_id < 0)
        return NULL;
    /* (inferência) permite mapear ação -> string; fallback para ID padrão */
    const char *text = menu_get_string(action_id);
    if (text == NULL || text[0] == '\0')
        text = menu_get_string(CONFESSIONAL_STRING_ID);
    return text;
}

bool confessional_record(int participant_id, int day, int hour, int mood)
{
    if (participant_id < 0 || day < 0 || hour < 0 || hour > 23 || mood < 0)
        return false;

    const char *text = confessional_text_for_action(CONFESSIONAL_STRING_ID);
    if (text == NULL || text[0] == '\0')
        return false;

    /* (inferência) se menu usar buffer estático, copiar antes de delegar */
    /* char buf[256]; snprintf(buf, sizeof(buf), "%s", text); text = buf; */

    return diary_add(participant_id, day, hour, mood, text);
}
```

## Teste headless proposto

```c
/* test_confessional_headless.c (inferência de stubs) */
#include <assert.h>
#include <stdio.h>
#include "confessional.h"

/* Stubs mínimos (inferência) */
static int diary_calls = 0;
bool diary_add(int pid, int day, int hour, int mood, const char *text) {
    diary_calls++;
    return text && text[0] != '\0';
}
const char *menu_get_string(int id) {
    return (id == CONFESSIONAL_STRING_ID) ? "confissao" : NULL;
}

int main(void) {
    assert(confessional_record(1, 2, 10, 3) == true);
    assert(diary_calls == 1);

    /* texto vazio / inválido */
    /* (inferência) forçar menu_get_string a retornar "" para testar false */

    /* entrada inválida */
    assert(confessional_record(-1, 2, 10, 3) == false);
    assert(confessional_record(1, 2, 25, 3) == false);

    printf("OK\n");
    return 0;
}
```

> Observação: stubs e limites (ex.: `hour > 23`) são inferências; ajuste aos headers reais.