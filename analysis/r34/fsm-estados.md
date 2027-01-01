# Relatório — Rodada 34: FSM dos participantes (estados reais de atividade na casa)

## 1. O que já funciona de verdade

- `fsm_init()` inicializa 12 slots de personagens com posições iniciais variadas, timers zerados e `needs_init()` por personagem.
- `fsm_update()` aplica decaimento de necessidades, efeitos do estado atual, timer de estado, transições probabilísticas e movimento básico.
- `pick_need_based_state()` e `pick_next_state()` já conectam necessidades críticas/baixas a estados como `EAT`, `SLEEP`, `WASH`, `BATH`, `SWIM`, `DANCING`, etc.
- `apply_state_effects()` já afeta fome, sono, higiene e diversão em estados principais.
- Estados temporizados já existem para atividades (`EAT`, `SLEEP`, `WASH`, `BATH`, `SWIM`, `EXERCISE`, `SIT`, `SWEEPING`, `COOKING`, conversa, etc.).
- `fsm_run_simulation()` permite execução headless por N ticks.
- `fsm_handle_mouse()` já permite definir alvo de caminhada para o personagem 0.
- Logging de transições com necessidades já existe.

Inferência: o núcleo da FSM social/needs já é funcional para simulação headless, mas ainda não representa uma casa com cômodos, objetos ou interações sociais pareadas.

## 2. Lacunas concretas rumo a jogável completo

- SDL/janela: este arquivo não contém loop de eventos/renderização; `fsm_handle_key()` é placeholder.
- Casa: não há mapa, cômodos, colisão, portas ou objetos; posições são coordenadas abstratas.
- Participantes: `relationship_scores[12]` e `action_queue[8]` existem, mas não são usados para pareamento social, conversa dirigida ou conflito.
- Paredão: não há votação, formação de paredão, eliminação ou estados terminais além de `DYING`.
- Áudio: nenhuma API de áudio é usada neste arquivo.
- Save: não há serialização/deserialização de `g_fsm`, personagens, necessidades ou timers.
- Atividades: vários estados sociais/especiais (`KISSING_*`, `CONSPIRACY_*`, `RECONCILE_*`, `BREAK_*`, `PRAISE_*`, `STEAL`, `CONFESS`, `SHIT`) não tinham duração explícita nem alvo espacial.
- Movimento: a conversão para `uint16_t` de valores negativos podia causar wrap/teleporte.
- `tick_counter` estático não é resetado em reinit, o que pode afetar logs em reinicializações repetidas (inferência).

## 3. Patch exato e pequeno

Substituir a função `update_character` existente por esta versão. Ela força duração mínima das atividades, corrige movimento com aritmética assinada e associa estados de atividade a alvos espaciais inferidos na casa.

```c
static void update_character(Character *ch, int char_id, float dt, int tick)
{
    needs_update(&ch->needs, dt);
    apply_state_effects(ch);

    ch->state_timer += dt;
    ch->tick_count++;

    bool should_transition = false;
    int transition_chance = needs_has_critical(&ch->needs) ? 25 : 10;
    if (rand() % 100 < transition_chance)
        should_transition = true;

    switch (ch->current_state) {
    case FSM_ST_WALK:
    case FSM_ST_WALK_PERSON:
    case FSM_ST_GOTOPERSON: {
        if (ch->x != ch->target_x || ch->y != ch->target_y) {
            int dx = (int)ch->target_x - (int)ch->x;
            int dy = (int)ch->target_y - (int)ch->y;
            int dist2 = dx * dx + dy * dy;
            if (dist2 > 9) {
                float speed = 100.0f * dt;
                int nx = (int)ch->x + (int)(dx * speed);
                int ny = (int)ch->y + (int)(dy * speed);
                if (nx < 0) nx = 0;
                if (nx > 65535) nx = 65535;
                if (ny < 0) ny = 0;
                if (ny > 65535) ny = 65535;
                ch->x = (uint16_t)nx;
                ch->y = (uint16_t)ny;
                should_transition = false;
            } else {
                ch->x = ch->target_x;
                ch->y = ch->target_y;
                should_transition = true;
            }
        } else {
            ch->target_x = (uint16_t)(100 + (rand() % 600));
            ch->target_y = (uint16_t)(100 + (rand() % 400));
            should_transition = false;
        }
        break;
    }

    case FSM_ST_EAT:
    case FSM_ST_SLEEP:
    case FSM_ST_WASH:
    case FSM_ST_BATH:
    case FSM_ST_SWIM:
    case FSM_ST_EXERCISE:
    case FSM_ST_SIT:
    case FSM_ST_SWEEPING:
    case FSM_ST_COOKING:
        if (ch->state_timer > 4.0f)
            should_transition = true;
        else
            should_transition = false;
        break;

    case FSM_ST_TALKING:
    case FSM_ST_LISTENING:
    case FSM_ST_GOSSIP:
    case FSM_ST_FLIRTING:
    case FSM_ST_JOKING:
        if (ch->state_timer > 2.5f)
            should_transition = true;
        else
            should_transition = false;
        break;

    case FSM_ST_KISSING_NO:
    case FSM_ST_KISSING_YES:
    case FSM_ST_CONSPIRACY_NO:
    case FSM_ST_CONSPIRACY_YES:
    case FSM_ST_RECONCILE_NO:
    case FSM_ST_RECONCILE_YES:
    case FSM_ST_BREAK_WRONG:
    case FSM_ST_BREAK_CORRECT:
    case FSM_ST_PRAISE_SWEEP:
    case FSM_ST_PRAISE_COOK:
    case FSM_ST_SHIT:
    case FSM_ST_STEAL:
    case FSM_ST_CONFESS:
        if (ch->state_timer > 2.0f)
            should_transition = true;
        else
            should_transition = false;
        break;

    case FSM_ST_DYING:
        should_transition = false;
        break;

    default:
        if (ch->state_timer > 1.5f)
            should_transition = true;
        break;
    }

    if (should_transition) {
        FsmState new_state = pick_next_state(ch);
        if (new_state != ch->current_state) {
            ch->previous_state = ch->current_state;
            ch->current_state = new_state;
            ch->state_timer = 0;
            ch->needs_printed = false;

            switch (new_state) {
            case FSM_ST_EAT:
            case FSM_ST_COOKING:
                ch->target_x = 520;
                ch->target_y = 180;
                break;
            case FSM_ST_SLEEP:
                ch->target_x = 180;
                ch->target_y = 160;
                break;
            case FSM_ST_WASH:
            case FSM_ST_BATH:
                ch->target_x = 700;
                ch->target_y = 160;
                break;
            case FSM_ST_SWIM:
                ch->target_x = 420;
                ch->target_y = 420;
                break;
            case FSM_ST_SWEEPING:
                ch->target_x = 300;
                ch->target_y = 300;
                break;
            case FSM_ST_EXERCISE:
            case FSM_ST_DANCING:
                ch->target_x = 260;
                ch->target_y = 360;
                break;
            default:
                break;
            }

            if (tick <= 100 || tick % g_fsm.print_interval == 0) {
                printf("[FSM] Tick %3d Char %2d: %-15s -> %-15s | ",
                       tick, char_id,
                       STATE_NAMES[ch->previous_state],
                       STATE_NAMES[ch->current_state]);
                needs_print(&ch->needs, char_id);
            }
        }
    }
}
```

## 4. Como testar headless

Compilar com o stub SDL:

```sh
gcc -DBBB_SDL_STUB src/*.c -lm -ldl -o bbb_headless
```

Se houver um `main` no projeto, executar diretamente. Caso contrário, usar um pequeno harness (inferência):

```c
#include "fsm.h"
int main(void)
{
    fsm_init();
    fsm_run_simulation(1000);
    fsm_shutdown();
    return 0;
}
```

Compilar o harness junto com `src/*.c` e rodar:

```sh
gcc -DBBB_SDL_STUB harness.c src/*.c -lm -ldl -o bbb_headless
./bbb_headless | head -n 40
```

Verificar ausência de crash, estados válidos em `STATE_NAMES`, necessidades finitas e transições impressas. Para regressão, rodar 10000 ticks e confirmar que não há wrap de coordenadas nem estado fora de `[0, FSM_ST_COUNT)`.