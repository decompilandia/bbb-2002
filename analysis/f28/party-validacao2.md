# frente 28 - party-validacao2 (nemotron)

TAREFA: auditar party (2a passagem): convidados duplicados/fora dos slots, fim de festa repetido, dia invalido.

---

### Bugs Concretos Encontrados

| Bug | Cenário | Correção Mínima (C) |
| :--- | :--- | :--- |
| **Dia inválido (limite superior)** | `party_start(day=999, theme=0)` aceita dia inexistente no jogo (BBB 2002 tem 78 dias), corrompendo `s_day` e lógica dependente. | Em `party_start`: `if (day >= GAME_MAX_DAYS) return false;` |
| **Tema inválido (limite superior)** | `party_start(day=1, theme=999)` aceita tema inexistente, corrompendo `s_theme`. | Em `party_start`: `if (theme >= GAME_MAX_THEMES) return false;` |

> **Nota**: `convidados duplicados/fora dos slots` e `fim de festa repetido` **já estão corretos** no código (validação `GAME_MAX_PARTICIPANTS`, checagem duplicata, guarda `!s_active` em `party_end`). `MAX_GUESTS=16` > `GAME_MAX_PARTICIPANTS=12` é seguro pois duplicatas são bloqueadas.

---

### Correções no Código (`src/party.c`)

```c
/* --- SUBSTITUA a função party_start INTEIRA --- */
bool party_start(int day, int theme) {
    if (!s_initialized) {
        return false;
    }
    if (theme < 0 || theme >= GAME_MAX_THEMES) {  /* +limite superior */
        return false;
    }
    if (day < 0 || day >= GAME_MAX_DAYS) {        /* +limite superior */
        return false;
    }
    s_active = true;
    s_day = day;
    s_theme = theme;
    s_guest_count = 0;
    memset(s_guests, 0, sizeof(s_guests));
    return true;
}
```

> **Requisito**: `game.h` deve definir `GAME_MAX_DAYS` (78) e `GAME_MAX_THEMES` (qtd temas original). Se não existirem, adicione em `game.h`:
> ```c
> #define GAME_MAX_DAYS 78
> #define GAME_MAX_THEMES 4  /* Exemplo: ajuste conforme tabela original */
> ```

---

### Teste Headless (`--selftest`)

```c
/* ===== tests/test_party_limits.c ===== */
#include "party.h"
#include "game.h"
#include <assert.h>
#include <stdio.h>

static void test_party_limits(void) {
    assert(party_init() == true);

    /* Dia inválido (>= GAME_MAX_DAYS) */
    assert(party_start(GAME_MAX_DAYS, 0) == false);
    assert(party_is_active() == false);
    assert(party_get_day() == -1);

    /* Tema inválido (>= GAME_MAX_THEMES) */
    assert(party_start(0, GAME_MAX_THEMES) == false);
    assert(party_is_active() == false);

    /* Válidos */
    assert(party_start(0, 0) == true);
    assert(party_is_active() == true);
    assert(party_get_day() == 0);
    assert(party_get_theme() == 0);
    party_end();

    /* Limites exatos (último dia/tema válido) */
    assert(party_start(GAME_MAX_DAYS - 1, GAME_MAX_THEMES - 1) == true);
    party_end();

    party_shutdown();
    printf("test_party_limits: OK\n");
}

/* Registre no runner de --selftest */
void party_selftest(void) { test_party_limits(); }
```

**Compilação teste**: `gcc -DBBB_SDL_STUB -Isrc tests/test_party_limits.c src/party.c src/game.c -o test_party && ./test_party`
