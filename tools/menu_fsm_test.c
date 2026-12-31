/*
 * Menu FSM Test - Menu Screen State Machine
 * Simulates Jogar/Continuar/Ajuda/Creditos/Sair selection with input events
 * clang -o menu_fsm_test tools/menu_fsm_test.c -lm
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/* Menu states for main menu */
typedef enum {
    MENU_MAIN,
    MENU_HELP,
    MENU_CREDITS,
    MENU_CONFIRM_QUIT,
    MENU_COUNT
} MenuState;

/* Menu items in main menu */
typedef enum {
    ITEM_JOGAR = 0,
    ITEM_CONTINUAR,
    ITEM_AJUDA,
    ITEM_CREDITOS,
    ITEM_SAIR,
    ITEM_COUNT
} MenuItem;

/* Input events */
typedef enum {
    INPUT_UP,
    INPUT_DOWN,
    INPUT_SELECT,
    INPUT_BACK,
    INPUT_QUIT
} InputEvent;

/* State machine context */
typedef struct {
    MenuState state;
    int selection;
    bool running;
    bool game_active;  /* Has saved game for Continuar */
    int ticks;
} MenuFSM;

/* State names */
static const char *STATE_STR[] = {
    "MENU_MAIN",
    "MENU_HELP", 
    "MENU_CREDITS",
    "MENU_CONFIRM_QUIT"
};

/* Menu item labels */
static const char *ITEM_STR[] = {
    "Jogar",
    "Continuar",
    "Ajuda",
    "Creditos",
    "Sair"
};

/* Initialize state machine */
void menu_fsm_init(MenuFSM *fsm)
{
    fsm->state = MENU_MAIN;
    fsm->selection = ITEM_JOGAR;
    fsm->running = true;
    fsm->game_active = false;
    fsm->ticks = 0;
}

/* Get item count for current state */
int get_item_count(MenuState state)
{
    if (state == MENU_MAIN) return ITEM_COUNT;
    return 0;  /* Sub-menus have no selectable items */
}

/* Handle input event in state - returns true if action taken */
bool menu_fsm_handle(MenuFSM *fsm, InputEvent event)
{
    int prev_state = fsm->state;
    int prev_sel = fsm->selection;
    bool transition = false;
    
    switch (fsm->state) {
    case MENU_MAIN:
        switch (event) {
        case INPUT_UP:
            fsm->selection--;
            if (fsm->selection < 0) 
                fsm->selection = ITEM_COUNT - 1;
            /* Skip Continuar if no game active */
            if (!fsm->game_active && fsm->selection == ITEM_CONTINUAR)
                fsm->selection--;
            break;
            
        case INPUT_DOWN:
            fsm->selection++;
            if (fsm->selection >= ITEM_COUNT)
                fsm->selection = 0;
            /* Skip Continuar if no game active */
            if (!fsm->game_active && fsm->selection == ITEM_CONTINUAR)
                fsm->selection++;
            break;
            
        case INPUT_SELECT:
            transition = true;
            switch (fsm->selection) {
            case ITEM_JOGAR:
                printf("[ACTION] NEW_GAME: Starting new game\n");
                fsm->running = false;
                break;
            case ITEM_CONTINUAR:
                if (fsm->game_active) {
                    printf("[ACTION] CONTINUE: Loading saved game\n");
                    fsm->running = false;
                }
                break;
            case ITEM_AJUDA:
                fsm->state = MENU_HELP;
                break;
            case ITEM_CREDITOS:
                fsm->state = MENU_CREDITS;
                break;
            case ITEM_SAIR:
                fsm->state = MENU_CONFIRM_QUIT;
                break;
            }
            break;
            
        case INPUT_QUIT:
            fsm->state = MENU_CONFIRM_QUIT;
            transition = true;
            break;
            
        default:
            break;
        }
        break;
        
    case MENU_HELP:
        if (event == INPUT_BACK || event == INPUT_SELECT) {
            fsm->state = MENU_MAIN;
            transition = true;
        }
        break;
        
    case MENU_CREDITS:
        if (event == INPUT_BACK || event == INPUT_SELECT) {
            fsm->state = MENU_MAIN;
            transition = true;
        }
        break;
        
    case MENU_CONFIRM_QUIT:
        switch (event) {
        case INPUT_UP:
        case INPUT_DOWN:
            /* Toggle yes/no - we just use selection to show */
            break;
        case INPUT_SELECT:
            printf("[ACTION] QUIT: Exiting game\n");
            fsm->running = false;
            break;
        case INPUT_BACK:
            fsm->state = MENU_MAIN;
            transition = true;
            break;
        default:
            break;
        }
        break;
    
    default:
        break;
    }
    
    /* Print transition if state changed */
    if (transition || prev_sel != fsm->selection) {
        if (prev_state != fsm->state) {
            printf("[TRANSITION] %s -> %s\n", 
                   STATE_STR[prev_state], STATE_STR[fsm->state]);
        }
        if (fsm->state == MENU_MAIN && prev_sel != fsm->selection) {
            printf("[SELECTION] %s (item %d)\n", 
                   ITEM_STR[fsm->selection], fsm->selection);
        }
    }
    
    return transition || prev_sel != fsm->selection;
}

/* Print current state */
void menu_fsm_print(MenuFSM *fsm)
{
    printf("\n=== Menu State: %s ===\n", STATE_STR[fsm->state]);
    if (fsm->state == MENU_MAIN) {
        printf("Items:\n");
        for (int i = 0; i < ITEM_COUNT; i++) {
            if (!fsm->game_active && i == ITEM_CONTINUAR)
                continue;
            printf("  %c %s\n", 
                   (i == fsm->selection) ? '>' : ' ',
                   ITEM_STR[i]);
        }
    } else if (fsm->state == MENU_HELP) {
        printf("Help Screen: Press ENTER or ESC to go back\n");
    } else if (fsm->state == MENU_CREDITS) {
        printf("Credits Screen: Press ENTER or ESC to go back\n");
    } else if (fsm->state == MENU_CONFIRM_QUIT) {
        printf("Confirm Quit: ENTER=Yes, ESC=No\n");
    }
    printf("Tick: %d\n", fsm->ticks);
}

/* Run test sequence */
void run_test_sequence(void)
{
    MenuFSM fsm;
    menu_fsm_init(&fsm);
    
    printf("\n========================================\n");
    printf("BBB 2002 - Menu FSM Test (rc0 r17)\n");
    printf("========================================\n\n");
    
    printf("=== INITIAL STATE ===\n");
    menu_fsm_print(&fsm);
    
    printf("\n=== TEST SEQUENCE ===\n");
    
    /* Navigate down through menu */
    printf("\n--- Navigate Down ---\n");
    menu_fsm_handle(&fsm, INPUT_DOWN); fsm.ticks++;
    menu_fsm_handle(&fsm, INPUT_DOWN); fsm.ticks++;
    menu_fsm_handle(&fsm, INPUT_DOWN); fsm.ticks++;
    menu_fsm_handle(&fsm, INPUT_DOWN); fsm.ticks++;
    
    /* Navigate back up */
    printf("\n--- Navigate Up ---\n");
    menu_fsm_handle(&fsm, INPUT_UP); fsm.ticks++;
    menu_fsm_handle(&fsm, INPUT_UP); fsm.ticks++;
    
    /* Enter Ajuda */
    printf("\n--- Enter Ajuda ---\n");
    menu_fsm_print(&fsm);
    menu_fsm_handle(&fsm, INPUT_SELECT); fsm.ticks++;
    menu_fsm_print(&fsm);
    menu_fsm_handle(&fsm, INPUT_BACK); fsm.ticks++;
    
    /* Enter Creditos */
    printf("\n--- Enter Creditos ---\n");
    menu_fsm_handle(&fsm, INPUT_DOWN); fsm.ticks++;
    menu_fsm_handle(&fsm, INPUT_SELECT); fsm.ticks++;
    menu_fsm_print(&fsm);
    menu_fsm_handle(&fsm, INPUT_BACK); fsm.ticks++;
    
    /* Test Sair with confirm */
    printf("\n--- Test Sair (with confirm) ---\n");
    menu_fsm_handle(&fsm, INPUT_DOWN); fsm.ticks++;
    menu_fsm_handle(&fsm, INPUT_DOWN); fsm.ticks++;
    menu_fsm_print(&fsm);
    menu_fsm_handle(&fsm, INPUT_SELECT); fsm.ticks++;
    menu_fsm_print(&fsm);
    menu_fsm_handle(&fsm, INPUT_BACK); fsm.ticks++;  /* Cancel */
    menu_fsm_print(&fsm);
    
    /* Start new game */
    printf("\n--- Start New Game (Jogar) ---\n");
    menu_fsm_handle(&fsm, INPUT_UP); fsm.ticks++;  /* Up to Creditos */
    menu_fsm_handle(&fsm, INPUT_UP); fsm.ticks++;  /* Up to Continuar */
    menu_fsm_handle(&fsm, INPUT_UP); fsm.ticks++;  /* Up to Jogar */
    menu_fsm_print(&fsm);
    menu_fsm_handle(&fsm, INPUT_SELECT); fsm.ticks++;
    
    printf("\n========================================\n");
    printf("Test Complete - %d ticks\n", fsm.ticks);
    printf("Running: %s\n", fsm.running ? "YES" : "NO");
    printf("========================================\n");
}

/* Run interactive mode */
void run_interactive(void)
{
    MenuFSM fsm;
    menu_fsm_init(&fsm);
    
    printf("\n========================================\n");
    printf("BBB 2002 - Menu FSM Interactive (rc0 r17)\n");
    printf("========================================\n");
    printf("Commands: w=up, s=down, enter=select, q=quit, esc=back\n");
    printf("========================================\n\n");
    
    while (fsm.running) {
        menu_fsm_print(&fsm);
        printf("\n> ");
        
        char buf[16];
        if (!fgets(buf, sizeof(buf), stdin))
            break;
        
        InputEvent event;
        bool valid = true;
        
        if (buf[0] == 'w' || buf[0] == 'W') {
            event = INPUT_UP;
        } else if (buf[0] == 's' || buf[0] == 'S') {
            event = INPUT_DOWN;
        } else if (buf[0] == '\n' || strncmp(buf, "enter", 5) == 0) {
            event = INPUT_SELECT;
        } else if (buf[0] == 27 || strncmp(buf, "esc", 3) == 0) {
            event = INPUT_BACK;
        } else if (buf[0] == 'q' || buf[0] == 'Q') {
            event = INPUT_QUIT;
        } else {
            valid = false;
            printf("Unknown command\n");
        }
        
        if (valid) {
            menu_fsm_handle(&fsm, event);
            fsm.ticks++;
        }
    }
    
    printf("\nExiting menu...\n");
}

int main(int argc, char *argv[])
{
    if (argc > 1 && strcmp(argv[1], "-i") == 0) {
        run_interactive();
    } else {
        run_test_sequence();
    }
    
    return 0;
}
