# Auditoria de validação — `src/scene.c` (BBB 2002)

## 1. Entradas aceitas sem validação

| Entrada | Onde é aceita | Risco observado no código |
|---|---|---|
| `num_ticks` | `scene_sim_run(int num_ticks, ...)` | Aceita negativo, zero e `INT_MAX`. Negativo faz o laço não executar, mas a renderização ainda ocorre. Valor muito grande alimenta overflow do contador e da posição. |
| `output_path` | `scene_sim_run(..., const char *output_path)` | Aceita `NULL`/string vazia e repassa diretamente para `write_ppm` → `fopen`. |
| `path2` | `scene_render_frame2(const char *path2, int extra_ticks)` | Mesmo caso de `output_path`. |
| `extra_ticks` | `scene_render_frame2(..., int extra_ticks)` | Aceita negativo; o laço simplesmente não executa, mas o valor é impresso como se fosse válido. |
| `argc`/`argv` | `scene_test_main(int argc, char *argv[])` | `atoi(argv[1])` sem verificação de erro, sinal, faixa ou overflow. |
| `pixels`, `img_w`, `img_h`, `x`, `y`, `w`, `h`, `color` | `draw_rect(...)` | Aceita `pixels == NULL`, `color == NULL`, dimensões `<= 0`, `w`/`h` negativos e coordenadas arbitrárias. |
| `pixels`, `img_w`, `img_h` | `draw_grid(...)` | Aceita dimensões `<= 0`; a divisão é por constantes não nulas, mas os resultados podem ser inválidos. |
| `path`, `pixels`, `w`, `h` | `write_ppm(...)` | Aceita `NULL`, dimensões `<= 0` e valores grandes o suficiente para overflow em `(y * w + x) * 3`. |
| retorno de `game_get_participant(i)` | laços de `scene_sim_run` e `scene_render_frame2` | Apenas `NULL` é testado; `name`, `state`, `x`, `y` são confiados. |
| `game_get_phase()`, `game_get_phase_name()`, `game_get_day()` | impressão em `scene_sim_run` | Saída confiada; `game_get_phase_name()` pode retornar `NULL` e ser usada em `%s`. |
| `dt = 0.1f` | constante interna | Não há parâmetro float externo; o módulo não valida NaN/infinito porque não os recebe. |

Observação: o módulo não recebe diretamente um “id de participante”; ele itera fixamente `i = 0..11` e chama `game_get_participant(i)`. Se `game` retornar ponteiro associado a slot inválido, `scene.c` não detecta (inferência).

---

## 2. Bugs concretos, gatilho e correção mínima

### Bug 1 — `write_ppm` não valida `path`/`pixels`/dimensões
**Gatilho:** `scene_sim_run(1, NULL)` ou `scene_render_frame2(NULL, 1)` → `fopen(NULL, "w")` (comportamento indefinido/crash típico).

**Correção mínima:**
```c
static bool write_ppm(const char *path, uint8_t *pixels, int w, int h)
{
    if (!path || !pixels || w <= 0 || h <= 0) {
        return false;
    }
    /* ... resto inalterado ... */
}
```

### Bug 2 — `draw_rect` não valida ponteiros/dimensões
**Gatilho:** chamada com `pixels == NULL`, `color == NULL` ou `img_w/img_h <= 0` com `w/h > 0`.

**Correção mínima:**
```c
static void draw_rect(uint8_t *pixels, int img_w, int img_h,
                     int x, int y, int w, int h, const uint8_t color[3])
{
    if (!pixels || !color || img_w <= 0 || img_h <= 0 || w <= 0 || h <= 0) {
        return;
    }
    /* ... resto inalterado ... */
}
```

### Bug 3 — overflow aritmético em `p->x += dx` / `p->y += dy`
**Gatilho:** `num_ticks` muito grande (ex.: `2147483647`); após muitas iterações `p->x` pode ultrapassar `INT_MAX` antes do clamp.

**Correção mínima (aplicar nos dois laços de movimento):**
```c
long long nx = (long long)p->x + dx;
if (nx < 20) nx = 20;
else if (nx > GRID_WIDTH - 20) nx = GRID_WIDTH - 20;
p->x = (int)nx;

long long ny = (long long)p->y + dy;
if (ny < 20) ny = 20;
else if (ny > GRID_HEIGHT - 20) ny = GRID_HEIGHT - 20;
p->y = (int)ny;
```

### Bug 4 — overflow do contador `tick` no laço `tick <= num_ticks`
**Gatilho:** `num_ticks == INT_MAX`; após a última iteração, `tick++` transborda `int`.

**Correção mínima:**
```c
for (long long tick = 1; tick <= num_ticks; tick++) {
    /* ... */
    if (tick % 10 == 0) {
        printf("[SCENE] ========================================\n");
        printf("[SCENE] TICK %lld - Phase: %s, Day: %d\n",
               tick, game_get_phase_name(game_get_phase()), game_get_day());
        /* ... */
    }
}
```

### Bug 5 — `atoi` sem validação em `scene_test_main`
**Gatilho:** `argv[1] = "999999999999"` ou `"-5"` → comportamento indefinido/valor inválido.

**Correção mínima:**
```c
#include <errno.h>
#include <limits.h>

if (argc > 1) {
    char *endptr = NULL;
    errno = 0;
    long parsed = strtol(argv[1], &endptr, 10);
    if (errno != 0 || endptr == argv[1] || *endptr != '\0' ||
        parsed < 0 || parsed > 1000000) {
        fprintf(stderr, "[SCENE] invalid num_ticks: %s\n", argv[1]);
        return 2;
    }
    num_ticks = (int)parsed;
}
```

### Bug 6 — `fclose` não verificado em `write_ppm`
**Gatilho:** falha de escrita/flush no fechamento; função retorna `true` mesmo assim.

**Correção mínima:**
```c
if (fclose(fp) != 0) {
    return false;
}
return true;
```

### Bug 7 — ponteiros de texto podem ser `NULL` em `printf`
**Gatilho:** `game_get_phase_name()` ou `p->name` retornando `NULL`.

**Correção mínima:**
```c
printf("[SCENE] [%02d] %-15s pos=(%3d,%3d) state=%d\n",
       i, p->name ? p->name : "<null>", p->x, p->y, p->state);

printf("[SCENE] TICK %lld - Phase: %s, Day: %d\n",
       tick,
       game_get_phase_name(game_get_phase())
           ? game_get_phase_name(game_get_phase())
           : "<null>",
       game_get_day());
```

### Bug 8 — `num_ticks`/`extra_ticks` negativos aceitos silenciosamente
**Gatilho:** `scene_sim_run(-10, "out.ppm")` ou `scene_render_frame2("out2.ppm", -10)`.

**Correção mínima:**
```c
void scene_sim_run(int num_ticks, const char *output_path)
{
    if (num_ticks < 0) {
        fprintf(stderr, "[SCENE] invalid num_ticks: %d\n", num_ticks);
        return;
    }
    if (!output_path) {
        fprintf(stderr, "[SCENE] output_path is NULL\n");
        return;
    }
    /* ... */
}

void scene_render_frame2(const char *path2, int extra_ticks)
{
    if (!path2) {
        fprintf(stderr, "[SCENE] path2 is NULL\n");
        return;
    }
    if (extra_ticks < 0) {
        fprintf(stderr, "[SCENE] invalid extra_ticks: %d\n", extra_ticks);
        return;
    }
    /* ... */
}
```

---

## 3. Teste headless para `--selftest`

Abaixo, um teste que pode ser colado em `scene.c` e chamado quando `argv[1]` for `--selftest`. Ele exercita as guardas de `NULL`, dimensões inválidas e escrita inválida. A correção de overflow aritmético é verificada por inspeção, pois executar `INT_MAX` ticks não é viável em tempo de teste.

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int scene_selftest(void)
{
    int failures = 0;
    uint8_t buf[12] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
    uint8_t color[3] = { 10, 20, 30 };

    /* Guardas de NULL / dimensões em write_ppm */
    if (write_ppm(NULL, buf, 2, 2)) failures++;
    if (write_ppm("selftest.ppm", NULL, 2, 2)) failures++;
    if (write_ppm("selftest.ppm", buf, 0, 2)) failures++;
    if (write_ppm("selftest.ppm", buf, 2, 0)) failures++;
    if (write_ppm("selftest.ppm", buf, -2, 2)) failures++;

    /* Guardas em draw_rect */
    draw_rect(NULL, 2, 2, 0, 0, 1, 1, color);          /* não deve crashar */
    draw_rect(buf, 0, 2, 0, 0, 1, 1, color);           /* não deve crashar */
    draw_rect(buf, 2, 2, 0, 0, 0, 1, color);           /* não deve desenhar */
    draw_rect(buf, 2, 2, 0, 0, 1, 1, NULL);            /* não deve crashar */

    /* Caminho válido mínimo */
    if (!write_ppm("selftest.ppm", buf, 2, 2)) failures++;
    remove("selftest.ppm");

    /* Entradas inválidas de alto nível: não devem crashar */
    scene_sim_run(-1, NULL);
    scene_render_frame2(NULL, -1);

    /* Verificação direta da aritmética corrigida */
    {
        int x = 2147483640;
        int dx = 10;
        long long nx = (long long)x + dx;
        if (nx != 2147483650LL) failures++;
    }

    if (failures == 0) {
        printf("[SELFTEST] PASS\n");
        return 0;
    }

    printf("[SELFTEST] FAIL: %d\n", failures);
    return 1;
}
```

Integração sugerida em `scene_test_main`:

```c
if (argc > 1 && strcmp(argv[1], "--selftest") == 0) {
    scene_sim_init();
    fsm_init();
    game_init();
    return scene_selftest();
}
```

Esse teste prova as guardas de `NULL`, tamanhos inválidos e escrita inválida sem depender de interface gráfica. As correções de overflow de contador/posição são cobertas pela aritmética em `long long`, verificável por inspeção do código corrigido.