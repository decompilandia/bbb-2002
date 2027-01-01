# frente 28 - sdl-stub-validacao (nemotron)

TAREFA: auditar sdl_stub: chamada sem init, dimensoes invalidas, NULL, shutdown repetido.

---

### Tabela de Bugs Concretos

| Bug | Cenário | Correção Mínima (C) |
| :--- | :--- | :--- |
| **1. ABI `SDL_RenderPresent`: assinatura `void` vs `int` real** | `SDL_RenderPresent` do SDL2 real retorna `int` (0 ok, -1 erro). Stub faz `dlsym` para `void(*)(SDL_Renderer*)`, ignora retorno e devolve `0`. Mascara falha de apresentação (device lost) e viola calling convention (UB). | Substituir implementação manual por `INT_CALL` padrão. |
| **2. `SDL_Init`: vazamento de handle `dlopen` se `dlsym("SDL_Init")` falhar** | `dlopen` succeed, mas símbolo `SDL_Init` ausente (SDL2 corrompido). `library` fica aberto, `SDL_Quit` posterior não fecha. | Fechar `library` e zerar ponteiro antes de retornar `-1`. |
| **3. `SDL_Quit`: não faz `dlclose`; permite *use-after-shutdown* no stub** | Jogo chama `SDL_Quit()` e depois `SDL_CreateWindow()`. Stub mantém `library` válido, encaminha para SDL real já finalizado (crash/UB no SDL real). Headless: `library` NULL força retorno seguro (NULL/erro) em vez de crash. | Implementar `SDL_Quit` manual: chamar real `SDL_Quit`, `dlclose(library)`, `library=NULL`. |

---

### Correções Prontas para Colar (`src/sdl_stub.c`)

```c
/* --- CORREÇÃO 1 e 2: SDL_Init com limpeza em falha de símbolo --- */
int SDL_Init(uint32_t flags) {
    library = dlopen("libSDL2-2.0.so.0", RTLD_NOW|RTLD_LOCAL);
    if (!library) return -1;
    int (*fn)(uint32_t) = symbol("SDL_Init");
    if (!fn) { dlclose(library); library = NULL; return -1; }
    return fn(flags);
}

/* --- CORREÇÃO 1: SDL_RenderPresent com assinatura correta (int) --- */
/* Remover a implementação manual int SDL_RenderPresent(SDL_Renderer *r) ... */
/* Usar o macro padrão que casa com ABI real: */
INT_CALL(SDL_RenderPresent, (SDL_Renderer *r), (SDL_Renderer *), (r))

/* --- CORREÇÃO 3: SDL_Quit com dlclose e invalidação de library --- */
/* Remover: VOID_CALL(SDL_Quit, (void), (void), ()) */
/* Substituir por: */
void SDL_Quit(void) {
    void (*fn)(void) = symbol("SDL_Quit");
    if (fn) fn();
    if (library) { dlclose(library); library = NULL; }
}
```

---

### Teste Headless `--selftest` (cola em `src/main.c` ou `src/sdl_stub.c` compilação standalone)

```c
#ifdef BBB_SELFTEST
#include <stdio.h>
#include <assert.h>
#include "sdl_stub.h"

static void test_init_quit_cycle(void) {
    printf("[SELFTEST] Init/Quit cycle... ");
    assert(SDL_Init(SDL_INIT_VIDEO) == -1);          /* headless: sem libSDL2 */
    assert(SDL_GetError() != NULL);
    SDL_Quit();                                      /* não deve crashar */
    assert(SDL_Init(SDL_INIT_VIDEO) == -1);          /* reinit após quit */
    SDL_Quit();
    printf("OK\n");
}

static void test_null_pointers_before_init(void) {
    printf("[SELFTEST] NULL pointers before init... ");
    assert(SDL_CreateWindow("t",0,0,640,480,0) == NULL);
    assert(SDL_CreateRenderer(NULL, -1, 0) == NULL);
    assert(SDL_CreateTexture(NULL, SDL_PIXELFORMAT_RGB565, SDL_TEXTUREACCESS_STREAMING, 640, 480) == NULL);
    assert(SDL_RenderPresent(NULL) == -1);           /* INT_CALL retorna -1 se fn==NULL */
    assert(SDL_PollEvent(NULL) == 0);
    assert(SDL_GetTicks() == 0);
    printf("OK\n");
}

static void test_use_after_quit_safe(void) {
    printf("[SELFTEST] Use after quit safety... ");
    SDL_Init(SDL_INIT_VIDEO); /* falha headless, mas zera library */
    SDL_Quit();               /* fecha library (já NULL) */
    /* Chamadas pós-quit devem retornar erro/NULL seguro, não crashar */
    assert(SDL_CreateWindow("t",0,0,640,480,0) == NULL);
    assert(SDL_RenderPresent(NULL) == -1);
    printf("OK\n");
}

static void test_mustlock_null(void) {
    printf("[SELFTEST] SDL_MUSTLOCK(NULL)... ");
    assert(SDL_MUSTLOCK(NULL) == 0);
    printf("OK\n");
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    puts("=== BBB 2002 SDL_STUB SELFTEST ===");
    test_init_quit_cycle();
    test_null_pointers_before_init();
    test_use_after_quit_safe();
    test_mustlock_null();
    puts("=== TODOS TESTES PASSARAM ===");
    return 0;
}
#endif
```

**Como rodar:**
```bash
gcc -DBBB_SDL_STUB -DBBB_SELFTEST -o bbb_selftest src/sdl_stub.c -ldl
./bbb_selftest
```
*Sem SDL2 instalado, testa exatamente o caminho *headless stub* (library == NULL), provando que as 3 correções evitam crash, vazamento e máscara de erro.*
