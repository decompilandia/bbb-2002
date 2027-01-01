# Relatório de Integração - Frente 15 (Strings Órfãs)

## Resumo
Integração das strings 300 ("Dia"), 301-307 (dias da semana) no HUD/calendário e 311/312 ("Jogo Pausado"/"Jogo Despausado") no overlay de pausa. Usa APIs existentes em `hud.h` e `menu.h`.

---

## 1. Implementação das Funções de Formatação (colar em `src/hud.c`)

```c
/* ===== src/hud.c - adicione após includes ===== */
#include "strings.h"  /* strings_get(int id) - declarada em strings.h */

/* Retorna nome do dia da semana (0=Domingo..6=Sábado) usando strings 301-307 */
const char *hud_day_name(int weekday)
{
    if (weekday < 0 || weekday > 6) return strings_get(301); /* fallback Domingo */
    return strings_get(301 + weekday); /* 301=Domingo ... 307=Sábado */
}

/* Retorna label de status de pausa usando strings 311/312 */
const char *hud_status_label(bool paused)
{
    return strings_get(paused ? 311 : 312); /* 311="Jogo Pausado", 312="Jogo Despausado" */
}

/* Helper interno: formata "Dia N" usando string 300 */
static char g_day_buf[32];
const char *hud_format_day(int day_number)
{
    /* string 300 = "Dia" */
    snprintf(g_day_buf, sizeof(g_day_buf), "%s %d", strings_get(300), day_number);
    return g_day_buf;
}
```

---

## 2. Pontos de Chamada no HUD (colar em `src/hud.c` dentro de `hud_render`)

```c
/* ===== src/hud.c - dentro de hud_render(int selected) ===== */
/* Topo: mostra "Dia N" + dia da semana */
int current_day = daycycle_get_day();          /* já existe em daycycle.h */
int weekday = (current_day - 1) % 7;           /* inferência: dia 1 = Domingo */
const char *day_str = hud_format_day(current_day);
const char *weekday_str = hud_day_name(weekday);

/* Exemplo de render (adapte às suas primitivas de texto): */
/* text_draw(day_str, HUD_BAR_X, 4, HUD_TEXT_COLOR); */
/* text_draw(weekday_str, HUD_BAR_X + 80, 4, HUD_TEXT_COLOR); */

/* Overlay de pausa (quando menu_get_state() == MENU_STATE_PAUSE) */
if (menu_get_state() == MENU_STATE_PAUSE) {
    const char *pause_label = hud_status_label(true);
    /* text_draw_centered(pause_label, 320, 200, HUD_TEXT_COLOR); */
}
```

---

## 3. Selftest (colar em `src/hud.c` no final do arquivo)

```c
/* ===== src/hud.c - selftest ===== */
#include <stdio.h>
#include <string.h>

int hud_selftest(void)
{
    int fails = 0;
    const char *s;

    /* Testa dias da semana (301-307) */
    for (int i = 0; i < 7; i++) {
        s = hud_day_name(i);
        if (!s || !*s) {
            printf("FAIL: hud_day_name(%d) vazio\n", i);
            fails++;
        }
    }
    /* Fora de range -> fallback Domingo */
    s = hud_day_name(-1);
    if (strcmp(s, hud_day_name(0)) != 0) {
        printf("FAIL: hud_day_name(-1) != Domingo\n");
        fails++;
    }
    s = hud_day_name(7);
    if (strcmp(s, hud_day_name(0)) != 0) {
        printf("FAIL: hud_day_name(7) != Domingo\n");
        fails++;
    }

    /* Testa labels de pausa (311/312) */
    s = hud_status_label(true);
    if (!s || !*s || strcmp(s, strings_get(311)) != 0) {
        printf("FAIL: hud_status_label(true) != string 311\n");
        fails++;
    }
    s = hud_status_label(false);
    if (!s || !*s || strcmp(s, strings_get(312)) != 0) {
        printf("FAIL: hud_status_label(false) != string 312\n");
        fails++;
    }

    /* Testa formatação "Dia N" (string 300) */
    s = hud_format_day(1);
    if (!strstr(s, strings_get(300)) || !strstr(s, "1")) {
        printf("FAIL: hud_format_day(1) não contém 'Dia 1'\n");
        fails++;
    }

    printf("hud_selftest: %s (%d falhas)\n", fails ? "FAIL" : "PASS", fails);
    return fails;
}
```

---

## 4. Integração no Menu de Pausa (colar em `src/menu.c` no handler de `MENU_STATE_PAUSE`)

```c
/* ===== src/menu.c - dentro de menu_render() case MENU_STATE_PAUSE: ===== */
/* Overlay usa string 311 já mapeada em MENU_STATE_PAUSE (id 311) */
const char *pause_title = menu_get_string(311); /* "Jogo Pausado" */
/* text_draw_centered(pause_title, 320, 180, HUD_TEXT_COLOR); */

/* Opção "Despausar" usa string 312 */
const char *resume_label = menu_get_string(312); /* "Jogo Despausado" */
/* menu_item_draw(resume_label, ...); */
```

---

## 5. Declaração Externa Necessária (adicione em `src/strings.h` se não existir)

```c
/* ===== src/strings.h ===== */
#ifndef BBB_STRINGS_H
#define BBB_STRINGS_H
#ifdef __cplusplus
extern "C" {
#endif
const char *strings_get(int id);  /* retorna string por ID ou "" se não existe */
#ifdef __cplusplus
}
#endif
#endif
```

---

## Onde Colar (máx. 10 linhas)

1. `src/hud.c`: includes → adicione `#include "strings.h"`
2. `src/hud.c`: após includes → cole **bloco 1** (funções `hud_day_name`, `hud_status_label`, `hud_format_day`)
3. `src/hud.c`: dentro de `hud_render` → cole **bloco 2** (pontos de chamada)
4. `src/hud.c`: final do arquivo → cole **bloco 3** (`hud_selftest`)
5. `src/menu.c`: dentro de `menu_render` case `MENU_STATE_PAUSE` → cole **bloco 4**
6. `src/strings.h`: crie/garanta a declaração do **bloco 5**

---

## Validação
Compile com `-DBBB_SDL_STUB` e execute `hud_selftest()` no `main` de teste. Espera-se **PASS (0 falhas)** se strings 300-307, 311, 312 existirem em `strings.txt`.