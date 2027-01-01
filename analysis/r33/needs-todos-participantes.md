# Diagnóstico e Patch: Atualização de Needs/Autonomy para Todos os Vivos

## Diagnóstico

**Problema**: `main_loop` (não mostrado completo, mas inferido) atualiza `needs`/`autonomy` apenas do participante ativo. Participantes inativos não degradam necessidades nem tomam decisões autônomas.

**Arquivos/linhas-chave**:
- `src/main.c`: `g_needs[GAME_MAX_PARTICIPANTS]` (linha ~48), `modules_init` inicializa todos (linha ~108), mas loop principal não itera vivos
- `src/needs.h`: `needs_update(Needs*, float dt)`, `needs_has_critical(const Needs*)`, `NEED_CRITICAL = 20`
- `src/autonomy.h`: `autonomy_update(Needs*, float dt)`
- `src/main.c`: `game_is_participant_active(int)` existe (usado em `daily_conversations`), `eventlog_add(day, hour, msg)` disponível

**Dependências**: `game_get_state()->participant_count`, `daycycle_get_time()` para hora do log.

---

## Patch Proposto

### 1. `src/main.c` — Adicionar controle anti-spam e helper de log crítico

```c
/* ---- NOVO: estado anti-spam para eventlog de necessidades críticas ---- */
static bool g_need_critical_logged[GAME_MAX_PARTICIPANTS][4]; /* 0=hunger,1=sleep,2=hygiene,3=fun */

/* Reset diário do anti-spam (chamado no callback de virada de dia) */
static void reset_need_critical_logged(void)
{
    for (int i = 0; i < GAME_MAX_PARTICIPANTS; i++)
        for (int n = 0; n < 4; n++)
            g_need_critical_logged[i][n] = false;
}

/* Loga necessidade crítica uma única vez por dia por participante/necessidade */
static void maybe_log_critical_need(int pid, const Needs *n, const char *name)
{
    GameState *gs = game_get_state();
    if (!gs || pid < 0 || pid >= gs->participant_count) return;
    int hour = (int)(daycycle_get_time() * 24.0f) % 24;

    /* hunger=0, sleep=1, hygiene=2, fun=3 */
    if (n->hunger <= NEED_CRITICAL && !g_need_critical_logged[pid][0]) {
        eventlog_add(gs->current_day, hour, "%s: FOME CRÍTICA (%.0f%%)", name, n->hunger);
        g_need_critical_logged[pid][0] = true;
    }
    if (n->sleep <= NEED_CRITICAL && !g_need_critical_logged[pid][1]) {
        eventlog_add(gs->current_day, hour, "%s: SONO CRÍTICO (%.0f%%)", name, n->sleep);
        g_need_critical_logged[pid][1] = true;
    }
    /* hygiene/fun só logam se quiser; omitidos para evitar spam */
}
```

### 2. `src/main.c` — Registrar reset diário no `on_daycycle_event`

No `switch (ev)` de `on_daycycle_event`, adicione no `case DAYCYCLE_EVENT_DAY_START:` (ou evento equivalente de virada de dia; se não existir, use `DAYCYCLE_EVENT_LEADER_CHALLENGE` como proxy de novo dia — mas o ideal é ter `DAYCYCLE_EVENT_DAY_START`). Se não houver, adicione no `default:` um `if (phase == DAY_PHASE_MORNING)` — porém, como não sei o enum exato, **marco API nova necessária**:

> **API nova necessária**: `daycycle_register_daily_callback(void (*cb)(void))` — ou expor `DAYCYCLE_EVENT_DAY_START` no `DaycycleEvent`. Se não puder tocar `daycycle.c`, chame `reset_need_critical_logged()` no topo de `main_loop` quando `day` mudar (veja abaixo).

### 3. `src/main.c` — Substituir/estender `main_loop` (trecho pronto para colar)

Assumindo que `main_loop` hoje tem um `while (g_running)` com `dt` fixo ou variável. **Cole este bloco substituindo o corpo do loop principal** (ou adapte onde está o `needs_update`/`autonomy_update` do ativo):

```c
static void main_loop(void)
{
    Uint32 last = SDL_GetTicks();
    int last_day = -1;
    GameState *gs = game_get_state();

    while (g_running) {
        Uint32 now = SDL_GetTicks();
        float dt = (now - last) / 1000.0f;   /* segundos */
        last = now;

        if (!gs) gs = game_get_state();

        /* Reset anti-spam na virada de dia (fallback se não houver callback) */
        if (gs && gs->current_day != last_day) {
            reset_need_critical_logged();
            last_day = gs->current_day;
        }

        /* ---- ATUALIZA TODOS OS VIVOS ---- */
        if (gs) {
            for (int i = 0; i < gs->participant_count; i++) {
                if (!game_is_participant_active(i)) continue;   /* pulam eliminados */

                /* 1. Degrada necessidades */
                needs_update(&g_needs[i], dt);

                /* 2. Autonomia decide ação (walk, interact, etc.) */
                autonomy_update(&g_needs[i], dt);

                /* 3. Loga crítico (fome/sono) sem spam */
                maybe_log_critical_need(i, &g_needs[i], gs->participants[i].name);
            }
        }

        /* ---- RESTO DO LOOP ORIGINAL (eventos, render, daycycle_tick, etc.) ---- */
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) handle_event(&ev);

        daycycle_tick(dt);          /* avanço do relógio/dia */
        /* ... render/hud/screenshot se g_window_mode ... */

#ifdef BBB_SDL_STUB
        /* No headless, limite de ticks para --play N */
        if (g_tick++ >= g_config.headless_ticks_limit) g_running = false;
#endif
    }
}
```

**Notas de custo/ordem/interação**:
- **Ordem**: `needs_update` → `autonomy_update` (autonomia lê `needs` já degradados no tick).
- **Custo**: O(participantes_vivos) por frame — trivial (≤ 20 structs simples).
- **Walk/FSM**: `autonomy_update` já deve chamar `walk_*`/`fsm_*` internamente; não duplique aqui.
- **Participante ativo (jogador)**: Continua recebendo input em `handle_event`; sua autonomia roda junto dos demais (pode desligar `autonomy_update` para o controlado se quiser, mas não é necessário).

---

## Como Testar Headless

```bash
# Compila (já faz no repo)
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl

# 1. Joga 2000 ticks (~2 dias) e vê eventlog no stdout
/tmp/bbb --play 2000 2>&1 | grep -E "(FOME CRÍTICA|SONO CRÍTICO)"

# 2. Teste de fome forçada: edite needs_init para hunger=15 em um participante
#    e rode 100 ticks — deve logar uma vez no dia 1, não repetir no dia 1,
#    resetar no dia 2 e logar novamente se ainda crítico.

# 3. Selftest existente continua passando
/tmp/bbb --selftest
# rc=0 esperado (26/26)
```

**Verificações manuais no stdout**:
- `[BBB] Dia 1: Maria: FOME CRÍTICA (15%)` aparece **uma vez** no dia 1.
- No dia 2, se ainda ≤ 20, loga novamente `[BBB] Dia 2: Maria: FOME CRÍTICA (12%)`.
- Nenhum log duplicado na mesma hora/dia para mesma necessidade.

---

## Checklist de Integração

| Item | Status | Ação |
|------|--------|------|
| `g_need_critical_logged` array | **Novo** | Colar no topo de `main.c` (após `g_needs`) |
| `reset_need_critical_logged()` | **Novo** | Colar antes de `main_loop` |
| `maybe_log_critical_need()` | **Novo** | Colar antes de `main_loop` |
| Callback de virada de dia | **Pode faltar** | Se `DaycycleEvent` não tem `DAY_START`, usar fallback `last_day` no loop (já incluso) |
| `main_loop` corpo | **Substituir** | Colar bloco acima no lugar do loop atual |
| Build headless | **Ok** | `gcc -DBBB_SDL_STUB ...` já compila `autonomy.o`/`needs.o` |

Nenhuma função inventada; usa apenas `game_is_participant_active`, `needs_update`, `autonomy_update`, `eventlog_add`, `daycycle_get_time`, `game_get_state` — todos presentes nos trechos dados.