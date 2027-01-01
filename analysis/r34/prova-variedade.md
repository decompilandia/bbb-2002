# Relatório da Rodada 34 — `prova.c` (Prova do Líder)

## 1. O que já funciona de verdade
- **Determinismo por seed**: `splitmix64` inicializado com `seed` garante resultados idênticos a cada execução.
- **Coleta de participantes**: Filtra eliminados (`PARTICIPANT_STATE_ELIMINATED`), copia `stamina`, `social`, `days_in_game` para `ProvaEntry`.
- **Cálculo de score único**: Fórmula fixa `stamina*3 + social*2 + dias*4 + (roll%101)` + bônus `+15` se `PROVA_MODE_PLAYABLE` e participante ativo.
- **Log textual completo**: `prova_log_append` escreve em buffer circular `PROVA_LOG_SIZE` com detalhes de cada participante e vencedor.
- **APIs de conveniência**: `prova_run`, `prova_simulate`, `prova_play`, `prova_run_on_game`, `prova_start*`, `prova_finish`, `prova_get_winner*`, `prova_write_log`.
- **Estado global**: `g_prova` gerencia contexto único; `prova_reset` limpa tudo.

## 2. Lacunas concretas rumo a jogável completo
| Área | Lacuna |
|------|--------|
| **Variedade de provas** | Apenas **um** tipo de prova (fórmula fixa). Faltam: resistência, quiz, habilidade, sorte, misto. |
| **Integração SDL/janela** | Zero código de renderização, input, timer de frame, HUD. |
| **Casa / participantes** | `game.h`/`participant.h` não fornecidos aqui; assumidos externos. |
| **Paredão** | Ausente — votação, contagem, eliminação. |
| **Áudio** | Nenhum `SDL_mixer`/`miniaudio`; silêncio total. |
| **Save/Load** | `prova_write_log` só exporta log texto; não serializa `GameState` nem `ProvaContext` binário. |
| **Modo jogável real** | `PROVA_MODE_PLAYABLE` só dá `+15` no score; sem mecânica de interação (teclas, tempo, UI). |
| **Multi-prova por semana** | API roda **uma** prova por chamada; não há agenda semanal nem tipos sorteados. |

> (inferência) `prova.h` define `ProvaMode`, `ProvaState`, `ProvaContext`, `ProvaEntry`, `GameState`, `Participant`, `game_get_state()`, constantes `GAME_MAX_PARTICIPANTS`, `PROVA_LOG_SIZE`.

## 3. Patch exato e pequeno — variedade de provas sem quebrar determinismo

**Estratégia**: usar `ctx->seed` para escolher **tipo de prova** (`seed % 4`) dentro de `prova_compute`.  
**Vantagens**: zero mudança em `prova.h`, zero campo novo em `ProvaContext`, 100 % determinístico, compilável com `gcc -DBBB_SDL_STUB src/*.c -lm -ldl`.

```c
/* Substitua a função prova_compute inteira em prova.c */
static void prova_compute(ProvaContext *ctx, GameState *game) {
    if (ctx == NULL) return;
    if (game == NULL) game = game_get_state();

    ctx->participant_count = 0;
    ctx->winner_id = -1;
    ctx->winner_name[0] = '\0';

    if (game != NULL) {
        for (int i = 0; i < game->participant_count &&
                        ctx->participant_count < GAME_MAX_PARTICIPANTS; i++) {
            Participant *p = &game->participants[i];
            if (p->state == PARTICIPANT_STATE_ELIMINATED) continue;

            ProvaEntry *e = &ctx->entries[ctx->participant_count];
            memset(e, 0, sizeof(*e));
            e->participant_id = p->id;
            snprintf(e->name, sizeof(e->name), "%s", p->name[0] ? p->name : "participante");
            e->stamina = p->stamina;
            e->social = p->social;
            e->days_in_game = p->days_in_game;
            ctx->participant_count++;
        }
    }

    uint64_t rng_state = ((uint64_t)ctx->seed * 0x9e3779b97f4a7c15ULL) ^ 0xc2b2ae3d27d4eb4fULL;
    if (rng_state == 0) rng_state = 1;

    /* ---- NOVO: tipo de prova derivado do seed ---- */
    int prova_type = (int)(ctx->seed % 4u);   /* 0=Resistência, 1=Quiz, 2=Agilidade, 3=Sorte */

    int best_score = -1;
    int best_id = -1;
    char best_name[32] = {0};

    for (int i = 0; i < ctx->participant_count; i++) {
        ProvaEntry *e = &ctx->entries[i];
        uint64_t roll = prova_splitmix64(&rng_state);
        e->random_roll = (uint32_t)(roll % 1000u);

        int base = (int)e->stamina * 3 + (int)e->social * 2 + (int)e->days_in_game * 4;
        int bonus = (int)(e->random_roll % 101u);

        switch (prova_type) {
            case 0: /* Resistência: stamina pesa 2×, social 0, dias 1× */
                e->score = (int)e->stamina * 6 + (int)e->days_in_game * 4 + bonus;
                break;
            case 1: /* Quiz: social 3×, stamina 1×, dias 0 */
                e->score = (int)e->social * 6 + (int)e->stamina * 2 + bonus;
                break;
            case 2: /* Agilidade: stamina 2×, social 2×, dias 0, roll 2× */
                e->score = (int)e->stamina * 4 + (int)e->social * 4 + bonus * 2;
                break;
            default: /* Sorte: apenas roll ampliado */
                e->score = bonus * 5;
                break;
        }

        if (ctx->mode == PROVA_MODE_PLAYABLE && game != NULL &&
            e->participant_id == game->active_participant_id) {
            e->score += 15;  /* mantém bônus jogador humano */
        }

        if (e->score > best_score ||
            (e->score == best_score && e->participant_id < best_id)) {
            best_score = e->score;
            best_id = e->participant_id;
            snprintf(best_name, sizeof(best_name), "%s", e->name);
        }
    }

    ctx->winner_id = best_id;
    snprintf(ctx->winner_name, sizeof(ctx->winner_name), "%s", best_name);
    ctx->state = PROVA_STATE_FINISHED;

    static const char *type_name[4] = {"Resistencia", "Quiz", "Agilidade", "Sorte"};
    prova_log_append(ctx, "PROVA DO LIDER: seed=%u headless=%s mode=%s tipo=%s participantes=%d\n",
                     ctx->seed, ctx->headless ? "sim" : "nao",
                     ctx->mode == PROVA_MODE_PLAYABLE ? "jogavel" : "simulada",
                     type_name[prova_type], ctx->participant_count);
    for (int i = 0; i < ctx->participant_count; i++) {
        ProvaEntry *e = &ctx->entries[i];
        prova_log_append(ctx, "  id=%d nome=%s stamina=%u social=%u dias=%u roll=%u score=%d%s\n",
                         e->participant_id, e->name, e->stamina, e->social,
                         e->days_in_game, e->random_roll, e->score,
                         e->participant_id == ctx->winner_id ? "  <== VENCEDOR" : "");
    }
    if (ctx->winner_id >= 0) {
        prova_log_append(ctx, "VENCEDOR: id=%d nome=%s score=%d\n",
                         ctx->winner_id, ctx->winner_name, best_score);
    } else {
        prova_log_append(ctx, "VENCEDOR: nenhum participante disponivel\n");
    }
}
```

## 4. Como testar headless
```bash
# 1. Compilar (assume src/ com game.c, participant.c, etc.)
gcc -DBBB_SDL_STUB -Iinclude src/*.c -lm -ldl -o bbb_headless

# 2. Rodar 10 seeds diferentes e confirmar variedade de tipos no log
for s in {1..10}; do
  ./bbb_headless --seed $s --headless --prova-only 2>&1 | grep -E 'tipo=|VENCEDOR'
done

# 3. Verificar determinismo: mesma seed → mesmo vencedor e mesmo tipo
./bbb_headless --seed 42 --headless --prova-only > /tmp/a.log
./bbb_headless --seed 42 --headless --prova-only > /tmp/b.log
diff /tmp/a.log /tmp/b.log && echo "OK determinístico"
```

> (inferência) `main.c` expõe `--seed`, `--headless`, `--prova-only`; ajuste conforme seu entry-point real.