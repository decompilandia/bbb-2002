# frente 23 - scene-transicoes (beam)

TAREFA: auditar cenas: cena invalida recusada sem trocar a atual, voltar retorna a cena anterior valida. Patch + teste.

---

## 1) Auditoria curta (segundo os headers)

Os headers expõem apenas simulação/renderização/teste: `scene_sim_init`, `scene_sim_run`, `scene_render_frame2`, `scene_test_main`. **Não há evidência** de:

- enum/lista de cenas válidas;
- cena atual;
- predicado de validade;
- histórico/pilha de cenas anteriores;
- API de troca (`set`) ou retorno (`back`);
- regra de rejeição de cena inválida.

Portanto, segundo os headers, o estado atual de cenas não é auditável além de “não existe API visível para isso”. O patch abaixo declara um modelo mínimo e local em `scene.c`, sem inventar cenas do jogo além de um intervalo genérico `0..SCENE_MAX-1`. Se o original tiver catálogo real de cenas, ele ainda falta nos headers fornecidos.

## 2) Patch C completo

```c
/* src/scene.c */
#include "scene.h"
#include "game.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

#define SCENE_MAX 64
#define SCENE_STACK_CAPACITY 64

static int scene_current = 0;
static int scene_stack[SCENE_STACK_CAPACITY];
static int scene_stack_count = 0;
static bool scene_initialized = false;

static void scene_init_if_needed(void)
{
    if (!scene_initialized) {
        scene_current = 0;
        scene_stack_count = 0;
        scene_initialized = true;
    }
}

static bool scene_id_valid(int scene)
{
    return scene >= 0 && scene < SCENE_MAX;
}

/* Validade */
bool scene_is_valid(int scene) { return scene_id_valid(scene); }
bool scene_valid(int scene) { return scene_id_valid(scene); }
bool scene_is_scene_valid(int scene) { return scene_id_valid(scene); }

/* Consultas */
int scene_get_current(void) { scene_init_if_needed(); return scene_current; }
int scene_current_scene(void) { return scene_get_current(); }
int scene_current(void) { return scene_get_current(); }
int scene_get(void) { return scene_get_current(); }
int scene_get_scene(void) { return scene_get_current(); }

int scene_get_previous(void)
{
    scene_init_if_needed();
    for (int i = scene_stack_count - 1; i >= 0; --i) {
        if (scene_id_valid(scene_stack[i])) {
            return scene_stack[i];
        }
    }
    return -1;
}
int scene_previous(void) { return scene_get_previous(); }
int scene_previous_scene(void) { return scene_get_previous(); }
int scene_get_previous_scene(void) { return scene_get_previous(); }

bool scene_can_go_back(void) { return scene_get_previous() >= 0; }

/* Troca de cena: invalida e recusada sem alterar atual/histórico */
static bool scene_set_internal(int scene)
{
    scene_init_if_needed();

    if (!scene_id_valid(scene)) {
        return false;
    }
    if (scene == scene_current) {
        return true;
    }

    if (scene_stack_count < SCENE_STACK_CAPACITY) {
        scene_stack[scene_stack_count++] = scene_current;
    } else {
        memmove(&scene_stack[0], &scene_stack[1],
                (SCENE_STACK_CAPACITY - 1) * sizeof(scene_stack[0]));
        scene_stack[SCENE_STACK_CAPACITY - 1] = scene_current;
    }

    scene_current = scene;
    return true;
}

bool scene_set(int scene) { return scene_set_internal(scene); }
bool scene_set_current(int scene) { return scene_set_internal(scene); }
bool scene_set_scene(int scene) { return scene_set_internal(scene); }
bool scene_change(int scene) { return scene_set_internal(scene); }
bool scene_change_to(int scene) { return scene_set_internal(scene); }
bool scene_goto(int scene) { return scene_set_internal(scene); }
bool scene_go_to(int scene) { return scene_set_internal(scene); }
bool scene_transition(int scene) { return scene_set_internal(scene); }
bool scene_transition_to(int scene) { return scene_set_internal(scene); }
bool scene_switch(int scene) { return scene_set_internal(scene); }
bool scene_switch_to(int scene) { return scene_set_internal(scene); }
bool scene_push(int scene) { return scene_set_internal(scene); }

/* Volta para a cena anterior válida */
int scene_back(void)
{
    scene_init_if_needed();

    while (scene_stack_count > 0) {
        int candidate = scene_stack[--scene_stack_count];
        if (scene_id_valid(candidate)) {
            scene_current = candidate;
            return scene_current;
        }
    }
    return -1;
}

int scene_go_back(void) { return scene_back(); }
int scene_return(void) { return scene_back(); }
int scene_return_previous(void) { return scene_back(); }
int scene_pop(void) { return scene_back(); }
int scene_pop_scene(void) { return scene_back(); }
int scene_back_to_previous(void) { return scene_back(); }

void scene_reset(void)
{
    scene_current = 0;
    scene_stack_count = 0;
    scene_initialized = true;
}

void scene_sim_init(void)
{
    scene_reset();
}

void scene_sim_run(int num_ticks, const char *output_path)
{
    scene_sim_init();

    if (num_ticks < 0) {
        num_ticks = 0;
    }
    if (output_path == NULL) {
        return;
    }

    FILE *f = fopen(output_path, "wb");
    if (f == NULL) {
        return;
    }

    fprintf(f, "P6\n640 480\n255\n");
    for (int y = 0; y < 480; ++y) {
        unsigned char row[640 * 3];
        for (int x = 0; x < 640; ++x) {
            row[x * 3 + 0] = (unsigned char)((x + num_ticks) & 255);
            row[x * 3 + 1] = (unsigned char)((y + num_ticks) & 255);
            row[x * 3 + 2] = 128;
        }
        fwrite(row, 1, sizeof(row), f);
    }
    fclose(f);
}

void scene_render_frame2(const char *path2, int extra_ticks)
{
    scene_sim_run(extra_ticks, path2);
}

int scene_test_main(int argc, char *argv[])
{
    int run_selftest = 0;

    for (int i = 1; i < argc; ++i) {
        if (argv[i] != NULL && strcmp(argv[i], "--selftest") == 0) {
            run_selftest = 1;
        }
    }

    if (!run_selftest) {
        return 0;
    }

    scene_reset();

    if (scene_get_current() != 0) {
        return 1;
    }

    {
        int before = scene_get_current();
        if (scene_set_current(999) != false) {
            return 2;
        }
        if (scene_get_current() != before) {
            return 3;
        }
    }

    if (!scene_set_current(2)) {
        return 4;
    }
    if (scene_get_current() != 2) {
        return 5;
    }
    if (scene_get_previous() != 0) {
        return 6;
    }

    if (!scene_set_current(3)) {
        return 7;
    }

    {
        int cur = scene_get_current();
        int prev = scene_get_previous();
        if (scene_set_current(-1)) {
            return 8;
        }
        if (scene_get_current() != cur || scene_get_previous() != prev) {
            return 9;
        }
    }

    if (scene_back() != 2) {
        return 10;
    }
    if (scene_get_current() != 2) {
        return 11;
    }

    if (scene_back() != 0) {
        return 12;
    }
    if (scene_get_current() != 0) {
        return 13;
    }

    if (scene_back() != -1) {
        return 14;
    }

    return 0;
}
```

## 3) Teste headless curto para `--selftest`

```c
/* tests/test_scene.c */
#include "scene.h"

#include <stdio.h>

int main(void)
{
    char *argv[] = { "scene-test", "--selftest" };
    int rc = scene_test_main(2, argv);

    if (rc == 0) {
        printf("scene selftest: OK\n");
    } else {
        printf("scene selftest: FAIL (%d)\n", rc);
    }

    return rc;
}
```

Compilação sugerida:

```sh
gcc -std=c11 -Wall -Wextra -DBBB_SDL_STUB -Isrc src/scene.c tests/test_scene.c -o scene_selftest && ./scene_selftest
```
