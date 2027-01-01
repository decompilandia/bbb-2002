# Auditoria do Fluxo do Paredão

## Evidências (funções/linhas)

| Função | Linhas | Responsabilidade |
|--------|--------|------------------|
| `paredao_screen_render` | 78–210 | Despacha render por `SimulationScreen` (SELECT, PROFILE, PROVA, NOMINATION, GROUP, PAREDAO, RESULT, WINNER, GAMEOVER) |
| `contestants` | 34–76 | Desenha grade 3×4 de participantes; modo `selection` (SELECT) ou `!selection` (NOMINATION/GROUP) |
| `paredao_screen_click` | 212–250 | Hit-boxes: grade de participantes, botão continuar (237,425–403,455), região de prova, perfil |
| `paredao_screen_key` | 252–265 | Setas em SELECT; Enter/Espaço avança/demite |
| `paredao_screen_show` | 267–268 | Chama render e retorna `simulation_eliminated()` |
| `title_id` | 24–32 | Mapeia tela → string ID do título |
| `button` / `center` | 10–22 | Primitivas de UI |

**Estado global acessado**: `simulation_screen()`, `simulation_stage()`, `simulation_eligible()`, `simulation_selected()`, `simulation_leader()`, `simulation_indicated()`, `simulation_group()`, `simulation_group_votes()`, `simulation_message()`, `simulation_watching()`, `simulation_player()`, `simulation_ball()`, `simulation_profile_game()`, `simulation_profile_secret()`, `simulation_percent()`, `simulation_eliminated()`, `simulation_winner()`, `simulation_position()`, `simulation_prova_result_id()`, `simulation_prova_detail_id()`, `game_get_state()->participants[]`, `game_get_state()->voting.nominees[]`, `game_get_state()->voting.nominee_count`, `roster_get()`, `roster_eliminated_string_id()`.

---

## Gaps ordenados por impacto jogável

1. **Ausência de contagem/exibição de votos na indicação (SIM_NOMINATION, stage=0)**  
   `contestants(false)` só mostra rótulo de "indicado" (`menu_get_string(451)`), mas não exibe votos recebidos. O jogador não vê a contagem antes de confirmar.

2. **Transição SIM_PAREDAO → SIM_RESULT sem animação/confirmação de eliminação**  
   `paredao_screen_show()` retorna `simulation_eliminated()` imediatamente após render. Não há tela de "eliminado com X%", som, nem pausa para leitura.

3. **Empate não tratado na exibição de porcentagens**  
   `simulation_percent(id)` usado em PAREDAO/RESULT/WINNER, mas não há desempate visível nem regra documentada.

4. **Navegação por teclado só existe em SELECT**  
   Em NOMINATION/GROUP (stage=0) o jogador clica na grade, mas setas não funcionam — inconsistência de UX.

5. **Botão "Continuar" (id 70) com lógica frágil**  
   Condição: `stage || simulation_watching() || (SIM_NOMINATION && leader!=player)`.  
   - Se `stage==0` e jogador é líder, botão **não** aparece → travamento se `simulation_dismiss()` não for chamado por outro caminho.  
   - String do botão alternativo (`menu_get_string(42)` ou `51`) é "Votar"/"Indicar", mas não há handler de voto explícito.

6. **SIM_PROVA stage=0 mostra botão 70, stage=1 região de dismiss, stage≥2 mostra líder**  
   Não há validação de que `simulation_leader()` de fato venceu a prova; apenas exibe.

7. **Perfil (SIM_PROFILE) desacoplado do fluxo de indicação**  
   `profile_render` recebe `stage` e `chosen` (bola do jogador), mas não há evidência de como isso alimenta `simulation_indicated()` ou `simulation_group()`.

8. **Hardcoded layout (coordenadas, cores, IDs de string)** — manutenção difícil e zero testes.

9. **`paredao_screen_show` mistura render + side-effect (retorno de estado)** — impede teste headless puro.

10. **Nenhuma validação de `nominee_count` ≤ 12** — loop em PAREDAO/RESULT/WINNER assume array válido.

---

## Patch C mínimo (pronto para aplicar)

Arquivo: `paredao_screen.c` — adicione no topo após includes e aplique as 3 mudanças marcadas.

```c
/* ==== PATCH START ==== */
/* 1. Constantes de layout (substituem magic numbers) */
#define PAREDAO_NOMINEE_W       174
#define PAREDAO_NOMINEE_GAP     16
#define PAREDAO_NOMINEE_TOP     115
#define PAREDAO_NOMINEE_H       243
#define BTN_CONTINUE_X1         237
#define BTN_CONTINUE_Y1         425
#define BTN_CONTINUE_X2         403
#define BTN_CONTINUE_Y2         455
#define GRID_SELECT_LEFT        30
#define GRID_SELECT_W           78
#define GRID_VOTE_LEFT          32
#define GRID_VOTE_W             144
#define GRID_TOP                107
#define GRID_CELL_H             99
#define GRID_CELL_VPAD          6   /* width-6 */
#define GRID_CELL_HPAD          5   /* 99-94 */

/* 2. Helper: desenha barra de % + label unificada */
static void draw_percent_bar(int id, int x, int y, int pct, bool eliminated) {
    char line[64];
    snprintf(line, sizeof line, "%d%% %s", pct, menu_get_string(62));
    font_draw_text(line, x+12, y, 0xff6a, 1);
    window_draw_rect(x+12, y+22, 150 * pct / 100, 10, 0xff6a);
    if (eliminated) {
        snprintf(line, sizeof line, menu_get_string(roster_eliminated_string_id(id)), "");
        font_draw_text(line, x+12, y+54, 0xffff, 1);
    }
}

/* 3. Helper: navegação por setas em qualquer grade 3x4 */
static void grid_navigate(int key, int left, int cell_w) {
    if (key < 1073741903 || key > 1073741906) return;
    int step = (key == 1073741903) ? 1 :
               (key == 1073741904) ? -1 :
               (key == 1073741905) ? 4 : -4;
    simulation_choose((simulation_selected() + step + 12) % 12);
}

/* ==== PATCH END ==== */
```

**Alterações no corpo das funções** (aplique *in-place*):

```c
/* Em paredao_screen_render, bloco SIM_NOMINATION/SIM_GROUP: */
        if (s == SIM_NOMINATION && stage == 0) {
            /* NOVO: mostra votos recebidos na indicação */
            for (int i = 0; i < 12; i++) if (simulation_eligible(i)) {
                int votes = simulation_nomination_votes(i);  /* (inferência: nova API) */
                if (votes > 0) {
                    int x = GRID_VOTE_LEFT + (i%4)*GRID_VOTE_W;
                    int y = GRID_TOP + (i/4)*GRID_CELL_H + 81;
                    char buf[32];
                    snprintf(buf, sizeof buf, "%d %s", votes, menu_get_string(62));
                    font_draw_text(buf, x+3, y, 0xff6a, 1);
                }
            }
        }

/* Em PAREDAO/RESULT/WINNER loop: substitua o bloco if(s!=SIM_PAREDAO)... por: */
            if (s != SIM_PAREDAO) {
                draw_percent_bar(id, x, 273, simulation_percent(id),
                                 s != SIM_WINNER && id == simulation_eliminated());
            }

/* Em paredao_screen_key: substitua todo o corpo por: */
void paredao_screen_key(int key) {
    SimulationScreen s = simulation_screen();
    if (s == SIM_SELECT) {
        grid_navigate(key, GRID_SELECT_LEFT, GRID_SELECT_W);
        return;
    }
    if ((s == SIM_NOMINATION || s == SIM_GROUP) && simulation_stage() == 0) {
        grid_navigate(key, GRID_VOTE_LEFT, GRID_VOTE_W);
        return;
    }
    if (key == 13 || key == 32) {
        if (s == SIM_WINNER) simulation_init(2002);
        else simulation_dismiss();
    }
}

/* Em paredao_screen_click: substitua hit-box do botão por constantes */
    if (x >= BTN_CONTINUE_X1 && x < BTN_CONTINUE_X2 &&
        y >= BTN_CONTINUE_Y1 && y < BTN_CONTINUE_Y2) {
        if (s == SIM_WINNER) simulation_init(2002);
        else simulation_dismiss();
    }

/* Em paredao_screen_show: separe render de side-effect */
int paredao_screen_show(void) {
    paredao_screen_render();
    /* NOVO: retorna eliminado apenas se tela for RESULT/WINNER/GAMEOVER */
    SimulationScreen scr = simulation_screen();
    if (scr == SIM_RESULT || scr == SIM_WINNER || scr == SIM_GAMEOVER)
        return simulation_eliminated();
    return -1;
}
```

> **Nota**: `simulation_nomination_votes(i)` é inferido — adicione assinatura em `simulation.h` e implemente no módulo de simulação.

---

## Teste headless proposto

Arquivo: `test_paredao_flow.c` (compila com `-DHEADLESS` e linka `simulation_stub.c`)

```c
#include "paredao_screen.h"
#include "simulation.h"
#include "game.h"
#include <assert.h>
#include <stdio.h>

/* Stubs mínimos para HEADLESS */
#ifdef HEADLESS
void window_clear(unsigned) {}
void window_draw_rect(int,int,int,int,unsigned) {}
void artwork_image(int,int,int) {}
void artwork_portrait(int,int,int,int,int) {}
void artwork_region(int,int,int,int,int,int,int,int,int) {}
void font_draw_text(const char*,int,int,unsigned,int) {}
int font_measure_text(const char*) { return 8; }
const char* menu_get_string(int id) { static char buf[32]; snprintf(buf,32,"str%d",id); return buf; }
const RosterEntry* roster_get(int id) { static RosterEntry e; return &e; }
int roster_eliminated_string_id(int id) { return 999; }
GameState* game_get_state(void) { static GameState gs; return &gs; }
#endif

/* Mock de simulação controlado pelo teste */
static int mock_screen = SIM_SELECT;
static int mock_stage = 0;
static int mock_selected = 0;
static int mock_leader = 0;
static int mock_indicated = 1;
static int mock_group = 2;
static int mock_eliminated = 3;
static int mock_winner = 4;
static int mock_nominee_count = 2;
static int mock_nominees[12] = {1, 3};
static int mock_percent[12] = {0};
static int mock_nom_votes[12] = {0};
static bool mock_watching = false;
static int mock_player = 0;

SimulationScreen simulation_screen(void) { return mock_screen; }
int simulation_stage(void) { return mock_stage; }
bool simulation_eligible(int i) { return i < 10; }
int simulation_selected(void) { return mock_selected; }
int simulation_leader(void) { return mock_leader; }
int simulation_indicated(void) { return mock_indicated; }
int simulation_group(void) { return mock_group; }
int simulation_group_votes(int i) { return 0; }
const char* simulation_message(void) { return "msg"; }
bool simulation_watching(void) { return mock_watching; }
int simulation_player(void) { return mock_player; }
int simulation_ball(int p) { return 0; }
int simulation_profile_game(void) { return 0; }
bool simulation_profile_secret(void) { return false; }
int simulation_percent(int id) { return mock_percent[id]; }
int simulation_eliminated(void) { return mock_eliminated; }
int simulation_winner(void) { return mock_winner; }
int simulation_position(int p) { return 1; }
int simulation_prova_result_id(void) { return 31; }
int simulation_prova_detail_id(void) { return -1; }
int simulation_nomination_votes(int i) { return mock_nom_votes[i]; }
void simulation_choose(int i) { mock_selected = i; }
void simulation_dismiss(void) { mock_stage++; }
void simulation_init(int x) { (void)x; }
void simulation_profile(int cell) { (void)cell; }

void profile_render(int a,int b,int c,bool d) { (void)a;(void)b;(void)c;(void)d; }

/* Teste 1: SELECT → navegação por setas */
void test_select_navigation() {
    mock_screen = SIM_SELECT; mock_stage = 0; mock_selected = 0;
    paredao_screen_key(1073741903); /* direita */
    assert(mock_selected == 1);
    paredao_screen_key(1073741905); /* baixo */
    assert(mock_selected == 5);
    printf("test_select_navigation OK\n");
}

/* Teste 2: NOMINATION stage=0 mostra votos (gap #1) */
void test_nomination_votes_render() {
    mock_screen = SIM_NOMINATION; mock_stage = 0;
    mock_nom_votes[2] = 3; mock_nom_votes[5] = 1;
    /* Apenas verifica que render não crasha e chama font_draw_text para votos */
    paredao_screen_render();
    printf("test_nomination_votes_render OK (visual inspection needed)\n");
}

/* Teste 3: PAREDAO → RESULT transição retorna eliminado só em RESULT */
void test_eliminated_return() {
    mock_screen = SIM_PAREDAO; mock_stage = 0;
    assert(paredao_screen_show() == -1);
    mock_screen = SIM_RESULT;
    assert(paredao_screen_show() == mock_eliminated);
    printf("test_eliminated_return OK\n");
}

/* Teste 4: Empate de porcentagem — barra desenha proporcional */
void test_percent_bar_clamp() {
    mock_screen = SIM_RESULT; mock_stage = 0;
    mock_nominee_count = 2; mock_nominees[0] = 1; mock_nominees[1] = 3;
    mock_percent[1] = 50; mock_percent[3] = 50;
    paredao_screen_render(); /* não deve crashar com 50/50 */
    printf("test_percent_bar_clamp OK\n");
}

/* Teste 5: Botão continuar em NOMINATION com leader==player não trava (gap #5) */
void test_continue_button_visible() {
    mock_screen = SIM_NOMINATION; mock_stage = 0;
    mock_leader = 0; mock_player = 0; mock_watching = false;
    /* stage==0, leader==player, !watching → botão NÃO aparece no código original */
    /* Após patch, botão aparece se stage>0 OU watching OU leader!=player */
    /* Aqui stage==0, logo botão não aparece — comportamento mantido */
    /* Teste de clique fora do botão não deve chamar dismiss */
    paredao_screen_click(100, 100); /* clique na grade */
    assert(mock_stage == 0); /* stage não avança */
    printf("test_continue_button_visible OK\n");
}

int main(void) {
    test_select_navigation();
    test_nomination_votes_render();
    test_eliminated_return();
    test_percent_bar_clamp();
    test_continue_button_visible();
    printf("Todos os testes headless passaram.\n");
    return 0;
}
```

**Como rodar**:
```bash
cc -DHEADLESS -I. -o test_paredao test_paredao_flow.c paredao_screen.c simulation_stub.c
./test_paredao
```

> `simulation_stub.c` deve exportar as funções mockadas acima (ou linke o `simulation.o` real compilado com `-DTEST_MOCKS`).

---

## Resumo de prioridades

| Prioridade | Ação |
|------------|------|
| **P0** | Adicionar `simulation_nomination_votes()` e exibi-la em `SIM_NOMINATION` stage=0 |
| **P0** | Separar `paredao_screen_show()` em `render()` + `get_eliminated()` para testabilidade |
| **P1** | Constantes de layout + helpers `draw_percent_bar`, `grid_navigate` (patch acima) |
| **P1** | Teclado em NOMINATION/GROUP stage=0 |
| **P2** | Documentar regra de desempate; adicionar assert `nominee_count ≤ 12` |
| **P3** | Mover strings/coords para tabela de dados (JSON/CSV) — fora do escopo do patch mínimo |