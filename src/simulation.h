#ifndef BBB_SIMULATION_H
#define BBB_SIMULATION_H
#include <stdbool.h>
#include <stdio.h>
#include "needs.h"
typedef enum {
    SIM_HOUSE, SIM_PROVA, SIM_NOMINATION, SIM_PAREDAO, SIM_RESULT, SIM_WINNER
} SimulationScreen;
void simulation_init(unsigned seed);
void simulation_shutdown(void);
void simulation_update(float dt);
void simulation_dismiss(void);
bool simulation_vote(int nominee);
SimulationScreen simulation_screen(void);
const char *simulation_message(void);
Needs *simulation_needs(void);
int simulation_leader(void);
int simulation_eliminated(void);
int simulation_winner(void);
int simulation_week(void);
void simulation_save(FILE *fp);
void simulation_load(FILE *fp);
#endif
