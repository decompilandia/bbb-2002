## Diagnóstico (concreto)

- `src/main.c`: o fluxo de paredão aparece truncado em `st...` (função `run_paredao`) e o log atual é só `log_event("Dia %d: paredao formado", day)` em `on_daycycle_event` (`DAYCYCLE_EVENT_PAREDAO`). Não há apuração exposta: quem votou em quem, placar, indicado do líder nem desempate.
- `src/eventlog.h`: `EVENTLOG_TEXT_MAX 256` e `EVENTLOG_CAPACITY 64`. Se cada voto virar uma entrada separada, uma temporada longa pode estourar a capacidade. O relatório deve ser compactado em poucas linhas.
- `src/relations.h`: existem `relations_get_affinity`, `relations_vote_paredao`, `relations_choose_vote`, `relations_cast_vote`, `relations_cast_paredao_vote`, mas não há estrutura de apuração nem API de relatório. Vou usar apenas `relations_get_affinity` (que existe) e calcular o voto deterministicamente no paredão.
- HUD: não precisa alterar renderizador; o relatório também fica no `eventlog`, que já tem `eventlog_render`/`eventlog_render_last` (existentes). Exponho uma string agregada para HUD via API nova marcada.

## Patch proposto

### 1) `src/main.c` — substituir/completar `run_paredao`

Use esta versão (ajuste a assinatura se sua chamada atual for `run_paredao(void)`; mantenha o corpo):

```c
/* Report agregado para HUD/eventlog. API nova. */
static char g_paredao_report_text[4096];

const char *paredao_report_get_text(void) /* API NOVA */
{
    return g_paredao_report_text;
}

/* Um paredao: lider indica quem menos gosta; casa vota por afinidade.
   Retorna id eliminado ou -1. */
static int run_paredao(int day)
{
    GameState *gs = game_get_state();
    if (!gs || gs->participant_count <= 1) return -1;

    /* Nominees: todos os ativos, exceto o lider (lider e imune). */
    int nominees[GAME_MAX_PARTICIPANTS];
    int ncount = 0;
    for (int i = 0; i < gs->participant_count; i++) {
        if (i == g_leader) continue;
        if (!game_is_participant_active(i)) continue;
        nominees[ncount++] = i;
    }
    if (ncount < 1) return -1;

    /* Indicado do lider: menor afinidade; desempate por menor id. */
    int leader_nominee = nominees[0];
    if (g_leader >= 0 && g_leader < gs->participant_count &&
        game_is_participant_active(g_leader)) {
        for (int k = 1; k < ncount; k++) {
            int cand = nominees[k];
            int aff_cand = relations_get_affinity(g_leader, cand);
            int aff_best = relations_get_affinity(g_leader, leader_nominee);
            if (aff_cand < aff_best ||
                (aff_cand == aff_best && cand < leader_nominee)) {
                leader_nominee = cand;
            }
        }
    }

    /* Votos: cada participante ativo vota no nominee de menor afinidade.
       Desempate deterministico por menor id. */
    int vote_target[GAME_MAX_PARTICIPANTS];
    int tally[GAME_MAX_PARTICIPANTS];
    for (int i = 0; i < gs->participant_count; i++) {
        vote_target[i] = -1;
        tally[i] = 0;
    }

    for (int voter = 0; voter < gs->participant_count; voter++) {
        if (!game_is_participant_active(voter)) continue;
        int choice = nominees[0];
        for (int k = 1; k < ncount; k++) {
            int cand = nominees[k];
            int aff_cand = relations_get_affinity(voter, cand);
            int aff_choice = relations_get_affinity(voter, choice);
            if (aff_cand < aff_choice ||
                (aff_cand == aff_choice && cand < choice)) {
                choice = cand;
            }
        }
        vote_target[voter] = choice;
        tally[choice]++;
    }

    /* Eliminado: maior placar; desempate deterministico por menor id. */
    int eliminated = nominees[0];
    for (int k = 1; k < ncount; k++) {
        int cand = nominees[k];
        if (tally[cand] > tally[eliminated] ||
            (tally[cand] == tally[eliminated] && cand < eliminated)) {
            eliminated = cand;
        }
    }

    int tie = 0;
    for (int k = 0; k < ncount; k++) {
        if (nominees[k] != eliminated &&
            tally[nominees[k]] == tally[eliminated]) {
            tie = 1;
            break;
        }
    }

    /* ----- Relatorio compacto no eventlog ----- */
    log_event("Dia %d: Paredao - indicado do lider: %s",
              day, gs->participants[leader_nominee].name);

    /* Linha de votos: "Ana->Bia; Beto->Carla; ..." */
    char votes_line[EVENTLOG_TEXT_MAX];
    votes_line[0] = '\0';
    int vpos = snprintf(votes_line, sizeof(votes_line),
                        "Dia %d: Votos:", day);
    int first = 1;
    for (int voter = 0; voter < gs->participant_count; voter++) {
        if (!game_is_participant_active(voter)) continue;
        int target = vote_target[voter];
        if (target < 0) continue;
        const char *sep = first ? " " : "; ";
        first = 0;
        int n = snprintf(votes_line + vpos, sizeof(votes_line) - (size_t)vpos,
                         "%s%s->%s", sep,
                         gs->participants[voter].name,
                         gs->participants[target].name);
        if (n < 0) break;
        vpos += n;
        if (vpos >= (int)sizeof(votes_line) - 1) break;
    }
    log_event("%s", votes_line);

    /* Placar: "*Maria=3, Ana=2" (* = indicado do lider). */
    char score_line[EVENTLOG_TEXT_MAX];
    score_line[0] = '\0';
    int spos = snprintf(score_line, sizeof(score_line),
                        "Dia %d: Placar:", day);
    for (int k = 0; k < ncount; k++) {
        int cand = nominees[k];
        const char *mark = (cand == leader_nominee) ? "*" : "";
        int n = snprintf(score_line + spos, sizeof(score_line) - (size_t)spos,
                         "%s %s%s=%d", k ? "," : "", mark,
                         gs->participants[cand].name, tally[cand]);
        if (n < 0) break;
        spos += n;
        if (spos >= (int)sizeof(score_line) - 1) break;
    }
    log_event("%s", score_line);

    if (tie) {
        log_event("Dia %d: Desempate deterministico (menor id): %s",
                  day, gs->participants[eliminated].name);
    }
    log_event("Dia %d: Eliminado: %s", day,
              gs->participants[eliminated].name);

    /* Texto agregado para HUD (API nova). */
    g_paredao_report_text[0] = '\0';
    snprintf(g_paredao_report_text, sizeof(g_paredao_report_text),
             "Paredao dia %d\nIndicado do lider: %s\nVotos:\n",
             day, gs->participants[leader_nominee].name);
    for (int voter = 0; voter < gs->participant_count; voter++) {
        if (!game_is_participant_active(voter)) continue;
        int target = vote_target[voter];
        if (target < 0) continue;
        char line[128];
        snprintf(line, sizeof(line), "  %s -> %s\n",
                 gs->participants[voter].name,
                 gs->participants[target].name);
        strncat(g_paredao_report_text, line,
                sizeof(g_paredao_report_text) -
                strlen(g_paredao_report_text) - 1);
    }
    strncat(g_paredao_report_text, "Placar:\n",
            sizeof(g_paredao_report_text) -
            strlen(g_paredao_report_text) - 1);
    for (int k = 0; k < ncount; k++) {
        int cand = nominees[k];
        char line[128];
        snprintf(line, sizeof(line), "  %s%s=%d%s\n",
                 (cand == leader_nominee) ? "* " : "  ",
                 gs->participants[cand].name, tally[cand],
                 (cand == eliminated) ? "  <- eliminado" : "");
        strncat(g_paredao_report_text, line,
                sizeof(g_paredao_report_text) -
                strlen(g_paredao_report_text) - 1);
    }
    if (tie) {
        char line[128];
        snprintf(line, sizeof(line),
                 "Desempate deterministico: menor id -> %s\n",
                 gs->participants[eliminated].name);
        strncat(g_paredao_report_text, line,
                sizeof(g_paredao_report_text) -
                strlen(g_paredao_report_text) - 1);
    }

    /* Eliminacao: use a API existente do projeto. */
    game_eliminate_participant(eliminated); /* API esperada; marque/substitua se o nome for outro */

    return eliminated;
}
```

### 2) `src/main.c` — expor a API nova no topo (se quiser HUD)

Adicione perto dos outros protótipos/statics:

```c
const char *paredao_report_get_text(void);
```

`paredao_report_get_text()` é **API nova** (marcada acima). Ela devolve o relatório multi-linha do último paredão. A HUD pode renderizar essa string diretamente; caso a HUD use apenas `eventlog`, nenhuma alteração de HUD é necessária porque o relatório já está no eventlog.

### 3) `src/relations.h` — opcional, só se quiser tipagem formal

Não é obrigatório para o patch. Se quiser formalizar, adicione (API nova marcada):

```c
/* API NOVA: relatorio textual do ultimo paredao */
const char *relations_paredao_report_text(void);
```

Mas, para não inventar função existente, recomendo deixar o relatório em `main.c` como acima e não adicionar stub em `relations.c`.

## Como testar headless

1. Build:

```bash
gcc -DBBB_SDL_STUB src/*.c -o /tmp/bbb -lm -ldl
```

2. Temporada completa:

```bash
/tmp/bbb --season 2002 | grep -Ei "Paredao|Votos|Placar|Desempate|Eliminado"
```

Esperado: linhas como

```text
[BBB] Dia 7: Paredao - indicado do lider: ...
[BBB] Dia 7: Votos: Ana->Bia; Beto->Carla; ...
[BBB] Dia 7: Placar: *Maria=3, Ana=2
[BBB] Dia 7: Eliminado: ...
```

3. Teste curto:

```bash
/tmp/bbb --play 700
```

4. Selftest:

```bash
/tmp/bbb --selftest
echo "rc=$?"
```

5. Se quiser validar HUD/eventlog em stub, o relatório também fica acessível por `paredao_report_get_text()` e as linhas continuam no eventlog renderizável por `eventlog_render_last`.

## Observações de compatibilidade

- `game_eliminate_participant` é a única chamada assumida como existente; se o projeto usar outro nome (ex.: `game_remove_participant`), substitua apenas essa linha.
- O desempate foi tornado determinístico de duas formas: voto individual por menor id em empate de afinidade; eliminação por maior placar e, em empate, menor id.
- O indicado do líder é marcado com `*` no placar e aparece em linha própria.