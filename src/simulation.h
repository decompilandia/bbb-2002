#ifndef BBB_SIMULATION_H
#define BBB_SIMULATION_H
#include <stdbool.h>
#include <stdio.h>
#include "needs.h"
typedef enum {
    SIM_HOUSE, SIM_PROVA, SIM_NOMINATION, SIM_PAREDAO, SIM_RESULT, SIM_WINNER,
    SIM_SELECT, SIM_PROFILE, SIM_GROUP, SIM_GAMEOVER, SIM_SCREEN_COUNT
} SimulationScreen;
void simulation_init(unsigned seed);
void simulation_shutdown(void);
void simulation_update(float dt);
void simulation_dismiss(void);
bool simulation_choose(int participant);
bool simulation_profile(int ball);
bool simulation_vote(int participant);
void simulation_auto(void); /* Explicit policy for CLI/tests; never window input. */
SimulationScreen simulation_screen(void);
const char *simulation_message(void);
Needs *simulation_needs(void);
/* Cozinha/mesa: um unico slot compartilhado, inferido de STRINGS 466-468. */
int simulation_table_food(void);       /* -1 = sem comida; senao autor */
bool simulation_cook_table(int actor);
bool simulation_eat_table(int actor);
bool simulation_steal_table(int actor);
const char *simulation_table_message(void);
const char *simulation_table_busy_message(void);
int simulation_stage(void);
int simulation_profile_game(void);
int simulation_profile_secret(void);
void simulation_set_day_minutes(int minutes);
int simulation_day_minutes(void);
int simulation_selected(void);
int simulation_player(void);
int simulation_trait(int id);
int simulation_ball(int id);
int simulation_popularity(int id);
void simulation_popularity_add(int id, int delta);
int simulation_group_votes(int id);
int simulation_percent(int id);
bool simulation_eligible(int id);
bool simulation_watching(void);
int simulation_indicated(void);
int simulation_group(void);
bool simulation_final(void);
int simulation_position(int id);
int simulation_leader(void);
/* Variantes da Prova do Lider (STRINGS 198-219), rodizio por semana
 * (inferencia: sem tabela de rodizio no decomp). detail = -1 sem detalhe. */
int simulation_prova_variant(void);
int simulation_prova_result_id(void);
int simulation_prova_detail_id(void);
int simulation_eliminated(void);
int simulation_winner(void);
int simulation_week(void);
void simulation_save(FILE *fp);
void simulation_load(FILE *fp);
#endif
