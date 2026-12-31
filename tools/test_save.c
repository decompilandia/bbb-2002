/*
 * Test save file write/read roundtrip
 * Compile: gcc -o test_save test_save.c -Isrc
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define SAVE_MAGIC 0x42424242  /* "BBBB" */
#define SAVE_VERSION 1
#define MAX_NAME_LEN 32
#define SAVE_PATH "test_save.dat"

typedef struct {
    uint32_t magic;
    uint32_t version;
    uint32_t checksum;
    char name[MAX_NAME_LEN];
    uint32_t score;
    uint32_t level;
    uint32_t lives;
    uint32_t flags;
} SaveData;

static uint32_t compute_checksum(const SaveData *data)
{
    uint32_t sum = 0;
    const uint8_t *ptr = (const uint8_t *)data;
    /* Skip checksum field itself */
    for (size_t i = 0; i < sizeof(SaveData); i++) {
        if (i >= 8 && i < 12) continue;  /* skip checksum field */
        sum += ptr[i];
    }
    return sum ^ 0xDEADBEEF;
}

static bool save_write(const char *path, const SaveData *data)
{
    FILE *f = fopen(path, "wb");
    if (!f) {
        perror("Failed to open save file for writing");
        return false;
    }
    
    size_t written = fwrite(data, sizeof(SaveData), 1, f);
    fclose(f);
    
    return written == 1;
}

static bool save_read(const char *path, SaveData *data)
{
    FILE *f = fopen(path, "rb");
    if (!f) {
        perror("Failed to open save file for reading");
        return false;
    }
    
    size_t bytes = fread(data, sizeof(SaveData), 1, f);
    fclose(f);
    
    return bytes == 1;
}

int main(void)
{
    SaveData original, loaded;
    bool success = true;
    
    printf("BBB 2002 Save File Roundtrip Test\n");
    printf("================================\n\n");
    
    /* Create test save data */
    memset(&original, 0, sizeof(original));
    original.magic = SAVE_MAGIC;
    original.version = SAVE_VERSION;
    strncpy(original.name, "TestPlayer", MAX_NAME_LEN - 1);
    original.score = 12345;
    original.level = 7;
    original.lives = 3;
    original.flags = 0x1234;
    original.checksum = compute_checksum(&original);
    
    /* Write */
    printf("Step 1: Writing save file to %s\n", SAVE_PATH);
    if (!save_write(SAVE_PATH, &original)) {
        fprintf(stderr, "FAILED: Could not write save file\n");
        return 1;
    }
    printf("  Wrote %zu bytes\n", sizeof(original));
    
    /* Clear and read back */
    memset(&loaded, 0, sizeof(loaded));
    
    printf("\nStep 2: Reading save file from %s\n", SAVE_PATH);
    if (!save_read(SAVE_PATH, &loaded)) {
        fprintf(stderr, "FAILED: Could not read save file\n");
        return 1;
    }
    printf("  Read %zu bytes\n", sizeof(loaded));
    
    /* Verify */
    printf("\nStep 3: Verifying data integrity\n");
    
    if (loaded.magic != SAVE_MAGIC) {
        fprintf(stderr, "FAILED: Magic mismatch (0x%08X != 0x%08X)\n", loaded.magic, SAVE_MAGIC);
        success = false;
    } else {
        printf("  Magic: OK (0x%08X)\n", loaded.magic);
    }
    
    if (loaded.version != SAVE_VERSION) {
        fprintf(stderr, "FAILED: Version mismatch (%u != %u)\n", loaded.version, SAVE_VERSION);
        success = false;
    } else {
        printf("  Version: OK (%u)\n", loaded.version);
    }
    
    if (strcmp(loaded.name, original.name) != 0) {
        fprintf(stderr, "FAILED: Name mismatch ('%s' != '%s')\n", loaded.name, original.name);
        success = false;
    } else {
        printf("  Name: OK ('%s')\n", loaded.name);
    }
    
    if (loaded.score != original.score) {
        fprintf(stderr, "FAILED: Score mismatch (%u != %u)\n", loaded.score, original.score);
        success = false;
    } else {
        printf("  Score: OK (%u)\n", loaded.score);
    }
    
    if (loaded.level != original.level) {
        fprintf(stderr, "FAILED: Level mismatch (%u != %u)\n", loaded.level, original.level);
        success = false;
    } else {
        printf("  Level: OK (%u)\n", loaded.level);
    }
    
    if (loaded.lives != original.lives) {
        fprintf(stderr, "FAILED: Lives mismatch (%u != %u)\n", loaded.lives, original.lives);
        success = false;
    } else {
        printf("  Lives: OK (%u)\n", loaded.lives);
    }
    
    if (loaded.flags != original.flags) {
        fprintf(stderr, "FAILED: Flags mismatch (0x%04X != 0x%04X)\n", loaded.flags, original.flags);
        success = false;
    } else {
        printf("  Flags: OK (0x%04X)\n", loaded.flags);
    }
    
    /* Verify checksum */
    uint32_t computed = compute_checksum(&loaded);
    if (loaded.checksum != computed) {
        fprintf(stderr, "FAILED: Checksum mismatch (0x%08X != 0x%08X)\n", loaded.checksum, computed);
        success = false;
    } else {
        printf("  Checksum: OK (0x%08X)\n", loaded.checksum);
    }
    
    /* Cleanup */
    printf("\nStep 4: Cleanup\n");
    if (remove(SAVE_PATH) == 0) {
        printf("  Deleted test file: %s\n", SAVE_PATH);
    } else {
        printf("  Warning: Could not delete test file\n");
    }
    
    /* Result */
    printf("\n================================\n");
    if (success) {
        printf("TEST PASSED: Roundtrip successful!\n");
        return 0;
    } else {
        printf("TEST FAILED\n");
        return 1;
    }
}
