#include "publicvote.h"
#include "game.h"

#include <math.h>
#include <string.h>

static bool g_initialized = false;
static int g_nominees[8];
static int g_percents[8];
static int g_count = 0;
static bool g_has_run = false;

static uint32_t g_rng_state = 0;

static void clear_state(void)
{
    g_count = 0;
    g_has_run = false;
    for (int i = 0; i < 8; i++) {
        g_nominees[i] = 0;
        g_percents[i] = 0;
    }
}

static void rng_seed(uint32_t seed)
{
    g_rng_state = seed;
}

static double rng_next(void)
{
    g_rng_state = g_rng_state * 1664525u + 1013904223u;
    return (double)g_rng_state / 4294967296.0;
}

bool publicvote_init(void)
{
    g_initialized = true;
    clear_state();
    return true;
}

void publicvote_shutdown(void)
{
    g_initialized = false;
    clear_state();
}

void publicvote_clear(void)
{
    clear_state();
}

bool publicvote_run(uint32_t seed, const int *nominees, int count, const float *weights)
{
    if (!g_initialized) {
        return false;
    }
    if (nominees == NULL) {
        clear_state();
        return false;
    }
    if (count < 2 || count > 8) {
        clear_state();
        return false;
    }

    for (int i = 0; i < count; i++) {
        /* Frente 24: indicado fora dos slots invalida a votacao. */
        if (nominees[i] < 0 || nominees[i] >= GAME_MAX_PARTICIPANTS) {
            clear_state();
            return false;
        }
        for (int j = 0; j < i; j++) {
            if (nominees[i] == nominees[j]) {
                clear_state();
                return false;
            }
        }
    }

    if (weights != NULL) {
        for (int i = 0; i < count; i++) {
            if (!isfinite(weights[i]) || weights[i] < 0.0f) {
                clear_state();
                return false;
            }
        }
    }

    double raw[8];
    double sum_raw = 0.0;

    rng_seed(seed);
    for (int i = 0; i < count; i++) {
        double weight = (weights != NULL) ? (double)weights[i] : 1.0;
        double factor = 1.0 / (weight + 1.0);
        double value = rng_next() * factor;
        raw[i] = value;
        sum_raw += value;
    }

    if (!(sum_raw > 0.0)) {
        for (int i = 0; i < count; i++) {
            raw[i] = 1.0;
        }
        sum_raw = (double)count;
    }

    double ideal[8];
    for (int i = 0; i < count; i++) {
        ideal[i] = raw[i] / sum_raw * 100.0;
    }

    int base[8];
    double remainder[8];
    int sum_base = 0;

    for (int i = 0; i < count; i++) {
        int value = (int)ideal[i];
        if (value < 0) {
            value = 0;
        }
        if (value > 100) {
            value = 100;
        }
        base[i] = value;
        remainder[i] = ideal[i] - (double)base[i];
        sum_base += base[i];
    }

    int extra = 100 - sum_base;
    if (extra < 0) {
        base[0] += extra;
        if (base[0] < 0) {
            base[0] = 0;
        }
        extra = 0;
    }
    if (extra > count) {
        extra = count;
    }

    int order[8];
    for (int i = 0; i < count; i++) {
        order[i] = i;
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            int a = order[i];
            int b = order[j];
            if (remainder[b] > remainder[a] ||
                (remainder[b] == remainder[a] && b < a)) {
                int tmp = order[i];
                order[i] = order[j];
                order[j] = tmp;
            }
        }
    }

    for (int i = 0; i < extra; i++) {
        base[order[i]]++;
    }

    int total = 0;
    for (int i = 0; i < count; i++) {
        total += base[i];
    }
    int difference = 100 - total;
    if (difference != 0 && count > 0) {
        base[0] += difference;
        if (base[0] < 0) {
            base[0] = 0;
        }
        if (base[0] > 100) {
            base[0] = 100;
        }
    }

    for (int i = 0; i < count; i++) {
        if (base[i] < 0) {
            base[i] = 0;
        }
        if (base[i] > 100) {
            base[i] = 100;
        }
    }

    for (int i = 0; i < count; i++) {
        g_nominees[i] = nominees[i];
        g_percents[i] = base[i];
    }
    g_count = count;
    g_has_run = true;

    (void)memset;

    return true;
}

int publicvote_count(void)
{
    return g_count;
}

int publicvote_percent(int participant_id)
{
    if (!g_initialized || !g_has_run) {
        return -1;
    }
    for (int i = 0; i < g_count; i++) {
        if (g_nominees[i] == participant_id) {
            return g_percents[i];
        }
    }
    return -1;
}

int publicvote_eliminated(void)
{
    if (!g_initialized || !g_has_run || g_count <= 0) {
        return -1;
    }

    int best_index = 0;
    for (int i = 1; i < g_count; i++) {
        if (g_percents[i] > g_percents[best_index]) {
            best_index = i;
        }
    }
    return g_nominees[best_index];
}
