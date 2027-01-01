# Auditoria de Validação — `src/autonomy.c` (BBB 2002)

## 1. Entradas aceitas sem validação adequada

| # | Função / Ponto | Entrada não validada | Consequência observada no código |
|---|----------------|----------------------|----------------------------------|
| 1 | `autonomy_walk(int id, int x, int y)` | `id` fora de `[0, GAME_MAX_PARTICIPANTS-1]` (chama `valid(id)` que usa `game_get_state()->participant_count`, mas `walk_order` recebe `id` direto) | Acesso fora de `actors[]` e `walk_order` com índice inválido. |
| 2 | `autonomy_interact(int id, int partner, int action, int third)` | `action` fora de `[380, 392]` (checa `action<380||action>392` mas **não** checa `third` quando `action!=388`) | `third` inválido propagado para `begin()` e depois para `social_result()` (acesso `a->third` sem checagem). |
| 3 | `autonomy_object(int id, int action, int x, int y)` | `action` fora de `[399, 416]` (checa limites) mas **não** valida `x`, `y` (podem ser negativos ou > tela) | `walk_order(id, x, y)` com coordenadas inválidas. |
| 4 | `autonomy_order(int id, int activity)` | `activity` fora de `[0, 4]` (checa) mas **não** valida retorno de `rooms_get(dest[activity])` (pode ser `NULL`) | Desreferência de ponteiro nulo em `r->x`, `r->w`, `r->y`, `r->h`. |
| 5 | `autonomy_actor_update(int id, Needs *n, float dt)` | `n == NULL` (checa `!n`) mas **não** valida `dt` (pode ser `NaN`, `INF`, negativo grande) | `needs_update(n, dt*.18f)` propaga `NaN`/`INF`; `a->timer+=dt` corrompe temporizador. |
| 6 | `autonomy_actor_update` | `id == simulation_player()` e `simulation_watching()` retorna verdadeiro → **não** retorna cedo, cai no `if(a->action==-1)` e executa lógica autônoma no jogador humano | Comportamento inesperado: jogador controlado pela IA. |
| 7 | `social_result(int id, Needs *n)` | `a->partner` pode ser inválido se `valid(target)` falhar (retorna cedo) mas `a->third` **não** é validado antes de `relations_get_state()->conspiracy[target]=a->third+1` | Escrita fora de `conspiracy[]` se `a->third >= 12` ou `< -1`. |
| 8 | `object_effect(int id, Needs *n, float dt)` | `simulation_cook_table(id)`, `simulation_eat_table(id)`, `simulation_steal_table(id)` podem retornar falso → `abort_object` chamado, mas `a->resolved` permanece `false` e `a->action` mantém valor → **reentrada** no próximo tick | Loop infinito de tentativa/falha sem limpar `a->action`. |
| 9 | `autonomy_reset(void)` | `GAME_MAX_PARTICIPANTS` pode ser > 12 (array `actors` tem tamanho fixo `GAME_MAX_PARTICIPANTS`, mas `witnessed[12]` e loops fixos em 12) | Se `GAME_MAX_PARTICIPANTS > 12`, `memset` limpa além do usado por `relations_get_state()->witnessed[12]`. |
|10| `low_need(int id, int action)` | `simulation_needs()[id]` acessado sem checar `id` (chamado apenas após `valid(id)` em `autonomy_action_available`, mas `autonomy_object` chama `low_need` **antes** de `valid(id)`? Não: `autonomy_object` checa `valid(id)` primeiro. **OK**.) |
|11| `autonomy_social_chance(int id, int partner, int action)` | `roster_attribute(id, ATTR_*)` chamado com `id` validado, mas `simulation_trait(id)` e `simulation_trait(partner)` podem retornar valores fora de `[0, 11]` (não documentado) | `switch` implícito em `if` pode ignorar traits desconhecidos → chance incorreta. |
|12| `autonomy_fsm_state(int id)` | Retorna `actors[id].fsm` se `id>=0 && id<16` (hardcoded 16) mas `actors` tem tamanho `GAME_MAX_PARTICIPANTS` | Se `GAME_MAX_PARTICIPANTS < 16`, leitura fora do array. |
|13| `autonomy_activity_name(int id)` | `walk_is_moving(id)` chamado sem validar `id` (função externa) | Possível crash em `walk_is_moving`. |
|14| `pool_swim_update(&swim[id], ...)` | `swim` array estático indexado por `id` sem checar `id < GAME_MAX_PARTICIPANTS` | Escrita fora de `swim[]` se `id` inválido. |

---

## 2. Bugs concretos — cenário, gatilho, correção mínima

### BUG-01: `autonomy_order` desreferencia `RoomInfo *` nulo
**Cenário:** `rooms_get(dest[activity])` retorna `NULL` (sala não carregada).  
**Gatilho:** `autonomy_order(id, 0)` com `ROOM_COZINHA` não inicializada.  
**Correção:**
```c
void autonomy_order(int id,int activity) {
    if(!valid(id)||activity<0||activity>4)return;
    if(activity==3) { /* ... unchanged ... */ return; }
    const RoomId dest[]={ROOM_COZINHA,ROOM_QUARTO,ROOM_BANHO,ROOM_SALA,ROOM_PISCINA};
    const RoomInfo *r=rooms_get(dest[activity]);
    if(!r) return;                       /* <-- ADICIONADO */
    int x=r->x+r->w/2,y=r->y+r->h/2;
    /* ... resto inalterado ... */
}
```

### BUG-02: `autonomy_actor_update` processa jogador humano em modo espectador
**Cenário:** `id == simulation_player()` e `simulation_watching() == true`.  
**Gatilho:** Jogador entra no modo câmera livre; IA assume controle.  
**Correção:**
```c
void autonomy_actor_update(int id,Needs *n,float dt) {
    if(!n||dt<=0||!valid(id))return;
    Actor *a=&actors[id]; Participant *p=game_get_participant(id);
    /* The human participant never receives an autonomous movement order. */
    if(id==simulation_player() && !simulation_watching()) return;
    if(id==simulation_player() && simulation_watching()) { a->action=-1; return; } /* <-- ADICIONADO */
    /* ... resto inalterado ... */
}
```

### BUG-03: `object_effect` não limpa `a->action` ao abortar por mesa ocupada
**Cenário:** `action==408` (cozinhar) e `simulation_cook_table(id)` falha → `abort_object` zera `a->action=-1` mas **não** zera `a->resolved` (já é `false`) e **não** impede reentrada imediata no próximo tick.  
**Gatilho:** Dois participantes tentam cozinhar simultaneamente; um falha, volta ao loop `a->action==-1` → `autonomy_order` → `autonomy_object` → `object_effect` novamente.  
**Correção:** (já faz `a->action=-1` em `abort_object`, mas `a->moving=false` e `strcpy(fsm,"DEFAULT")`; porém `a->resolved` continua `false` — **não há bug real aqui**, `abort_object` zera `action`. **Retirado**.)

### BUG-04: `social_result` usa `a->third` sem validar em `action==388` (conspiração)
**Cenário:** `autonomy_interact(id, partner, 388, third)` chamado com `third >= 12` ou `third < -1` (validação só existe para `third==id||third==partner`).  
**Gatilho:** Script/mod injeta `third=15`.  
**Correção:**
```c
bool autonomy_interact(int id,int partner,int action,int third) {
    if(!valid(id)||!valid(partner)||id==partner||action<380||action>392)return false;
    if(!autonomy_action_available(id,partner,action)) { /* ... */ return false; }
    if(action==388 && (!valid(third)||third==id||third==partner))return false;
    if(action==388 && (third < 0 || third >= GAME_MAX_PARTICIPANTS)) return false; /* <-- ADICIONADO */
    Participant *p=game_get_participant(partner);
    begin(id,action,partner,third,p->x+12,p->y+8); return true;
}
```

### BUG-05: `autonomy_actor_update` propaga `dt` inválido (`NaN`, `INF`, negativo)
**Cenário:** Motor de jogo passa `dt = 0.0f/0.0f` ou `-1e9`.  
**Gatilho:** Pausa/despausa bugada, `dt` não clampado.  
**Correção:**
```c
void autonomy_actor_update(int id,Needs *n,float dt) {
    if(!n||!valid(id))return;
    if(!(dt > 0.0f && dt < 10.0f)) return; /* <-- ADICIONADO: clamp razoável (10s/frame máx) */
    /* ... resto inalterado ... */
}
```

### BUG-06: `autonomy_fsm_state` lê fora de `actors[]` se `GAME_MAX_PARTICIPANTS < 16`
**Cenário:** Compilação com `GAME_MAX_PARTICIPANTS = 12` (padrão).  
**Gatilho:** UI chama `autonomy_fsm_state(15)`.  
**Correção:**
```c
const char *autonomy_fsm_state(int id) {
    return (id>=0 && id<GAME_MAX_PARTICIPANTS) ? actors[id].fsm : "DEFAULT"; /* <-- USA CONSTANTE */
}
```

### BUG-07: `pool_swim_update` indexa `swim[id]` sem checar limites
**Cenário:** `id >= GAME_MAX_PARTICIPANTS`.  
**Gatilho:** `autonomy_actor_update` chamado com `id` inválido (já checado `valid(id)` antes, mas `valid` usa `participant_count` ≤ `GAME_MAX_PARTICIPANTS`; se `participant_count == GAME_MAX_PARTICIPANTS`, `id` max = `GAME_MAX_PARTICIPANTS-1` → **OK**. **Retirado**.)

### BUG-08: `witness` escreve `witnessed[i][offender] = victim+1` sem checar `offender < 12`
**Cenário:** `offender >= 12` (ex.: `id` inválido passado a `social_result` → `witness(id, ...)`).  
**Gatilho:** `action==388` com `third` inválido (ver BUG-04) → `witness(id, a->third)` com `a->third >= 12`.  
**Correção:** (já coberto pelo BUG-04; `witness` checa `valid(victim)` mas não `offender`. Adicionar em `witness`):
```c
static void witness(int offender,int victim) {
    if(!valid(victim) || !valid(offender)) return; /* <-- ADICIONADO valid(offender) */
    Participant *p=game_get_participant(offender);
    for(int i=0;i<12;i++)if(valid(i) && i!=offender) {
        Participant *o=game_get_participant(i);
        if(abs(o->x-p->x)<110 && abs(o->y-p->y)<65)
            relations_get_state()->witnessed[i][offender]=victim+1;
    }
}
```

### BUG-09: `autonomy_object` aceita `action==413` (confessionário) sem checar se já resolveu
**Cenário:** `action==413` entra em `object_effect`, `a->resolved` vira `true`, mas **não** zera `a->action` → próximo tick `a->action==413` e `a->resolved==true` → `switch` cai em `case 413` novamente → `needs_apply_fun` duplicado.  
**Gatilho:** Participante fica no confessionário > 12s (timer zera action).  
**Correção:** (timer > 12 zera action no final de `autonomy_actor_update`; mas `a->resolved` impede reexecução do `switch`? Não: `if(!a->resolved)` guarda popularity/log, mas `switch` roda **sempre**. `case 413` não tem `break` após `strcpy/needs` → **fallthrough** para `case 415`? Não, `case 413:` tem `break` implícito por `}` do switch. **Porém** `needs_apply_fun` chamado toda frame enquanto `timer<=12`. **Correção:** mover `needs_apply_fun` para bloco `if(!a->resolved)` ou zerar action ao resolver.
```c
    case 413:
        strcpy(a->fsm,"CONFESS");
        if(!a->resolved) needs_apply_fun(n,dt*2); /* <-- SÓ APLICA UMA VEZ */
        break;
```

### BUG-10: `autonomy_action_available` chama `low_need(id, action)` que acessa `simulation_needs()[id]` sem checar `id` (já validado antes) — **OK**.

### BUG-11: `autonomy_actor_update` usa `rand()%11` para escolher parceiro em `activity==3` — viés módulo, mas **não** bug de validação.

### BUG-12: `autonomy_order` para `activity==4` (piscina) calcula `x=392+id%3*7; y=218+id%2*4` — hardcoded, mas **não** validação.

---

## 3. Teste headless `--selftest`

```c
/* autonomy_selftest.c — compilar junto com autonomy.c e rodar via --selftest */
#include "autonomy.h"
#include "game.h"
#include "simulation.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

static void reset_world(void) {
    game_init(); simulation_init(); autonomy_reset();
    /* garante 12 participantes ativos */
    for(int i=0;i<12;i++) game_get_state()->participants[i].active=true;
    game_get_state()->participant_count=12;
}

int main(void) {
    reset_world();

    /* TEST-01: autonomy_order com sala NULL não crasha */
    rooms_unload_all(); /* força rooms_get retornar NULL */
    autonomy_order(0, 0); /* cozinha */
    assert(actors[0].action == -1); /* deve abortar silenciosamente */
    printf("[OK] TEST-01 autonomy_order sala NULL\n");

    /* TEST-02: jogador em modo watching não recebe ação autônoma */
    simulation_set_player(0);
    simulation_set_watching(true);
    autonomy_actor_update(0, simulation_needs(), 1.0f);
    assert(actors[0].action == -1);
    simulation_set_watching(false);
    printf("[OK] TEST-02 jogador watching\n");

    /* TEST-03: autonomy_interact rejeita third inválido em conspiração */
    assert(!autonomy_interact(0, 1, 388, 15)); /* third >= 12 */
    assert(!autonomy_interact(0, 1, 388, -2)); /* third < 0 */
    assert(autonomy_interact(0, 1, 388, 2));   /* válido */
    printf("[OK] TEST-03 third inválido\n");

    /* TEST-04: dt NaN/INF/negativo não corrompe estado */
    Needs n = {50,50,50,50,50};
    autonomy_actor_update(0, &n, NAN);
    assert(actors[0].action == -1); /* early return */
    autonomy_actor_update(0, &n, -1.0f);
    assert(actors[0].action == -1);
    autonomy_actor_update(0, &n, INFINITY);
    assert(actors[0].action == -1);
    printf("[OK] TEST-04 dt inválido\n");

    /* TEST-05: autonomy_fsm_state fora de limites retorna DEFAULT */
    assert(strcmp(autonomy_fsm_state(15), "DEFAULT") == 0);
    assert(strcmp(autonomy_fsm_state(-1), "DEFAULT") == 0);
    printf("[OK] TEST-05 fsm_state bounds\n");

    /* TEST-06: witness com offender inválido não escreve fora */
    relations_get_state()->witnessed[5][15] = 0; /* limpa lixo */
    witness(15, 3); /* offender=15 inválido */
    assert(relations_get_state()->witnessed[5][15] == 0);
    printf("[OK] TEST-06 witness offender inválido\n");

    /* TEST-07: confessionário não duplica fun por frame */
    reset_world();
    autonomy_object(0, 413, 100, 100); /* confessionário */
    float fun_before = simulation_needs()[0].fun;
    for(int i=0;i<10;i++) autonomy_actor_update(0, &simulation_needs()[0], 1.0f);
    float fun_after = simulation_needs()[0].fun;
    /* fun deve ter subido ~2 (uma vez), não 20 */
    assert(fun_after - fun_before < 5.0f);
    printf("[OK] TEST-07 confessionário single apply\n");

    printf("\n=== TODOS OS TESTES PASSARAM ===\n");
    return 0;
}
```

### Como integrar
No `main.c` ou entry point:
```c
if(argc>1 && strcmp(argv[1],"--selftest")==0) return autonomy_selftest_main();
```
Compile `autonomy_selftest.c` junto (mesmo `GAME_MAX_PARTICIPANTS`).