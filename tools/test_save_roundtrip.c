/*
 * Season State Roundtrip Test for BBB 2002
 * Tests save/load functionality with full season game state
 * Compile: gcc -o test_save_roundtrip test_save_roundtrip.c -Isrc -L. -l:save.o -lm
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#include "save.h"
#include "game.h"

#define TEST_SAVE_FILE "test_season_roundtrip.sav"

/* Test season configuration */
#define TEST_PARTICIPANT_COUNT 12
#define TEST_TOTAL_DAYS 7

/* Verify macros */
#define TEST_ASSERT(cond, msg) do { \
    if (!(cond)) { \
        fprintf(stderr, "FAIL: %s (line %d)\n", msg, __LINE__); \
        return false; \
    } \
} while(0)

/*******************************************************************************
 * Season State Setup
 ******************************************************************************/
static bool setup_test_season(GameState *state)
{
    int i;
    const char *test_names[] = {
        "Alice", "Bruno", "Carla", "Diego",
        "Elena", "Felipe", "Gina", "Hugo",
        "Iris", "Joao", "Kelly", "Lucas"
    };
    
    if (!state) return false;
    
    memset(state, 0, sizeof(GameState));
    
    /* Initialize season state */
    state->current_day = 5;
    state->current_phase = DAY_PHASE_AFTERNOON;
    state->day_tick = 12345;
    state->game_flags = 0xDEADBEEF;
    state->paused = false;
    
    /* Add participants */
    state->participant_count = TEST_PARTICIPANT_COUNT;
    for (i = 0; i < TEST_PARTICIPANT_COUNT; i++) {
        state->participants[i].id = i + 1;
        strncpy(state->participants[i].name, test_names[i], 31);
        state->participants[i].name[31] = '\0';
        state->participants[i].state = PARTICIPANT_STATE_ALIVE;
        state->participants[i].room_id = i % 5;
        state->participants[i].x = 100 + i * 50;
        state->participants[i].y = 200 + i * 30;
        state->participants[i].flags = 0x12345678;
        state->participants[i].days_in_game = 5;
        state->participants[i].votes_received = i % 3;
        state->participants[i].stamina = 75 + i * 2;
        state->participants[i].social = 60 + i * 3;
    }
    
    /* Mark one participant as eliminated */
    state->participants[3].state = PARTICIPANT_STATE_ELIMINATED;
    state->participants[3].days_in_game = 3;
    
    /* Set up voting state (Paredão) */
    state->active_participant_id = 7;
    state->voting.nominees[0] = 5;
    state->voting.nominees[1] = 8;
    state->voting.nominees[2] = 11;
    state->voting.nominee_count = 3;
    state->voting.votes_cast = 7;
    state->voting.elimination_active = true;
    
    return true;
}

/*******************************************************************************
 * Save season state to file using save.c API
 ******************************************************************************/
static bool save_season_state(const char *filename, const GameState *state)
{
    FILE *fp;
    uint8_t buffer[SAVE_GLOBAL_STATE_SIZE];
    uint8_t obj_meta[SAVE_OBJ_META_A_SIZE];
    int i;
    
    if (!filename || !state) return false;
    
    fp = fopen(filename, "wb");
    if (!fp) {
        perror("Failed to open save file");
        return false;
    }
    
    /* Write magic header */
    if (!Save_Write(&save_magic, sizeof(uint32_t), fp)) {
        fclose(fp);
        return false;
    }
    
    /* Serialize GameState to global_state buffer */
    memset(buffer, 0, sizeof(buffer));
    memcpy(buffer + 0, &state->current_day, sizeof(int));
    memcpy(buffer + 4, &state->current_phase, sizeof(DayPhase));
    memcpy(buffer + 8, &state->day_tick, sizeof(int));
    memcpy(buffer + 12, &state->participant_count, sizeof(int));
    memcpy(buffer + 16, &state->active_participant_id, sizeof(int));
    memcpy(buffer + 20, &state->game_flags, sizeof(uint32_t));
    memcpy(buffer + 24, &state->paused, sizeof(bool));
    memcpy(buffer + 28, &state->voting, sizeof(state->voting));
    
    /* Write global state block */
    if (!Save_Write(buffer, SAVE_GLOBAL_STATE_SIZE, fp)) {
        fclose(fp);
        return false;
    }
    
    /* Write participant data as dynamic blocks */
    for (i = 0; i < state->participant_count; i++) {
        int16_t id = (int16_t)state->participants[i].id;
        
        /* Write participant ID */
        if (!Save_WriteShortInt(&id, fp)) {
            fclose(fp);
            return false;
        }
        
        /* Write participant data block */
        memset(obj_meta, 0, sizeof(obj_meta));
        memcpy(obj_meta + 0, state->participants[i].name, 32);
        memcpy(obj_meta + 32, &state->participants[i].state, sizeof(ParticipantState));
        memcpy(obj_meta + 36, &state->participants[i].room_id, sizeof(int));
        memcpy(obj_meta + 40, &state->participants[i].x, sizeof(int));
        memcpy(obj_meta + 44, &state->participants[i].y, sizeof(int));
        memcpy(obj_meta + 48, &state->participants[i].stamina, sizeof(uint8_t));
        memcpy(obj_meta + 49, &state->participants[i].social, sizeof(uint8_t));
        
        if (!Save_Write(obj_meta, SAVE_OBJ_META_A_SIZE, fp)) {
            fclose(fp);
            return false;
        }
    }
    
    fclose(fp);
    return true;
}

/*******************************************************************************
 * Load season state from file using save.c API
 ******************************************************************************/
static bool load_season_state(const char *filename, GameState *state)
{
    FILE *fp;
    uint32_t magic;
    uint8_t buffer[SAVE_GLOBAL_STATE_SIZE];
    uint8_t obj_meta[SAVE_OBJ_META_A_SIZE];
    int16_t id;
    int i;
    
    if (!filename || !state) return false;
    
    fp = fopen(filename, "rb");
    if (!fp) {
        perror("Failed to open load file");
        return false;
    }
    
    /* Read and validate magic */
    if (!Save_Read(&magic, sizeof(uint32_t), fp)) {
        fclose(fp);
        return false;
    }
    
    if (magic != SAVE_MAGIC) {
        fprintf(stderr, "Invalid save magic: 0x%08X (expected 0x%08X)\n", magic, SAVE_MAGIC);
        fclose(fp);
        return false;
    }
    
    /* Read global state block */
    if (!Save_Read(buffer, SAVE_GLOBAL_STATE_SIZE, fp)) {
        fclose(fp);
        return false;
    }
    
    /* Deserialize from buffer */
    memset(state, 0, sizeof(GameState));
    memcpy(&state->current_day, buffer + 0, sizeof(int));
    memcpy(&state->current_phase, buffer + 4, sizeof(DayPhase));
    memcpy(&state->day_tick, buffer + 8, sizeof(int));
    memcpy(&state->participant_count, buffer + 12, sizeof(int));
    memcpy(&state->active_participant_id, buffer + 16, sizeof(int));
    memcpy(&state->game_flags, buffer + 20, sizeof(uint32_t));
    memcpy(&state->paused, buffer + 24, sizeof(bool));
    memcpy(&state->voting, buffer + 28, sizeof(state->voting));
    
    /* Read participant data blocks */
    for (i = 0; i < state->participant_count; i++) {
        if (!Save_ReadShortInt(&id, fp)) {
            break;
        }
        
        state->participants[i].id = id;
        
        if (!Save_Read(obj_meta, SAVE_OBJ_META_A_SIZE, fp)) {
            fclose(fp);
            return false;
        }
        
        memcpy(state->participants[i].name, obj_meta + 0, 32);
        state->participants[i].name[31] = '\0';
        memcpy(&state->participants[i].state, obj_meta + 32, sizeof(ParticipantState));
        memcpy(&state->participants[i].room_id, obj_meta + 36, sizeof(int));
        memcpy(&state->participants[i].x, obj_meta + 40, sizeof(int));
        memcpy(&state->participants[i].y, obj_meta + 44, sizeof(int));
        memcpy(&state->participants[i].stamina, obj_meta + 48, sizeof(uint8_t));
        memcpy(&state->participants[i].social, obj_meta + 49, sizeof(uint8_t));
    }
    
    fclose(fp);
    return true;
}

/*******************************************************************************
 * Verification
 ******************************************************************************/
static bool verify_season_state(const GameState *original, const GameState *loaded)
{
    int i;
    
    TEST_ASSERT(original->current_day == loaded->current_day, "Day mismatch");
    TEST_ASSERT(original->current_phase == loaded->current_phase, "Phase mismatch");
    TEST_ASSERT(original->day_tick == loaded->day_tick, "Day tick mismatch");
    TEST_ASSERT(original->participant_count == loaded->participant_count, "Participant count mismatch");
    TEST_ASSERT(original->active_participant_id == loaded->active_participant_id, "Active participant mismatch");
    TEST_ASSERT(original->game_flags == loaded->game_flags, "Game flags mismatch");
    TEST_ASSERT(original->paused == loaded->paused, "Paused state mismatch");
    
    /* Verify voting state */
    TEST_ASSERT(original->voting.nominee_count == loaded->voting.nominee_count, "Nominee count mismatch");
    TEST_ASSERT(original->voting.votes_cast == loaded->voting.votes_cast, "Votes cast mismatch");
    TEST_ASSERT(original->voting.elimination_active == loaded->voting.elimination_active, "Elimination flag mismatch");
    
    for (i = 0; i < 3; i++) {
        TEST_ASSERT(original->voting.nominees[i] == loaded->voting.nominees[i], "Nominee ID mismatch");
    }
    
    /* Verify participants */
    for (i = 0; i < original->participant_count; i++) {
        char label[64];
        const Participant *orig_p = &original->participants[i];
        const Participant *load_p = &loaded->participants[i];
        
        snprintf(label, sizeof(label), "Participant %d name", i);
        TEST_ASSERT(strcmp(orig_p->name, load_p->name) == 0, label);
        
        snprintf(label, sizeof(label), "Participant %d state", i);
        TEST_ASSERT(orig_p->state == load_p->state, label);
        
        snprintf(label, sizeof(label), "Participant %d room", i);
        TEST_ASSERT(orig_p->room_id == load_p->room_id, label);
        
        snprintf(label, sizeof(label), "Participant %d position", i);
        TEST_ASSERT(orig_p->x == load_p->x && orig_p->y == load_p->y, label);
        
        snprintf(label, sizeof(label), "Participant %d stamina", i);
        TEST_ASSERT(orig_p->stamina == load_p->stamina, label);
        
        snprintf(label, sizeof(label), "Participant %d social", i);
        TEST_ASSERT(orig_p->social == load_p->social, label);
    }
    
    return true;
}

/*******************************************************************************
 * Test runner
 ******************************************************************************/
int main(void)
{
    GameState original, loaded;
    bool success = true;
    
    printf("=== BBB 2002 Season State Roundtrip Test ===\n\n");
    
    /* Setup test data */
    printf("[1/4] Setting up test season state...\n");
    if (!setup_test_season(&original)) {
        fprintf(stderr, "FAILED: Could not setup test season\n");
        return 1;
    }
    printf("  Created season: Day %d, Phase %d, %d participants\n",
           original.current_day, original.current_phase, original.participant_count);
    
    /* Save */
    printf("\n[2/4] Saving season state to '%s'...\n", TEST_SAVE_FILE);
    if (!save_season_state(TEST_SAVE_FILE, &original)) {
        fprintf(stderr, "FAILED: Could not save season state\n");
        return 1;
    }
    printf("  Save successful\n");
    
    /* Load */
    printf("\n[3/4] Loading season state from '%s'...\n", TEST_SAVE_FILE);
    memset(&loaded, 0, sizeof(loaded));
    if (!load_season_state(TEST_SAVE_FILE, &loaded)) {
        fprintf(stderr, "FAILED: Could not load season state\n");
        return 1;
    }
    printf("  Load successful\n");
    
    /* Verify */
    printf("\n[4/4] Verifying roundtrip integrity...\n");
    if (!verify_season_state(&original, &loaded)) {
        fprintf(stderr, "FAILED: Roundtrip verification failed\n");
        success = false;
    } else {
        printf("  All fields verified OK\n");
    }
    
    /* Detailed comparison output */
    printf("\n--- Comparison Details ---\n");
    printf("Original: Day %d, Phase %d, Tick %d\n", 
           original.current_day, original.current_phase, original.day_tick);
    printf("Loaded:   Day %d, Phase %d, Tick %d\n",
           loaded.current_day, loaded.current_phase, loaded.day_tick);
    printf("Participants: %d original, %d loaded\n",
           original.participant_count, loaded.participant_count);
    printf("Voting state: %s, %d votes cast\n",
           loaded.voting.elimination_active ? "ACTIVE" : "inactive",
           loaded.voting.votes_cast);
    
    /* Cleanup */
    printf("\n[Cleanup] Removing test file...\n");
    if (remove(TEST_SAVE_FILE) == 0) {
        printf("  Deleted: %s\n", TEST_SAVE_FILE);
    } else {
        printf("  Warning: Could not delete test file\n");
    }
    
    /* Result */
    printf("\n=== RESULT: %s ===\n", success ? "PASS" : "FAIL");
    return success ? 0 : 1;
}
