# frente 15 - prova-variantes (nemotron)

TAREFA: a Prova do Lider hoje so usa a variante bola (STRING 199). Implemente a LOGICA PURA das 8 variantes sugeridas pelas strings 198-219 e pelos 8 minijogos de perfil (81-88): sorteio deterministico com seed de quem vence cada variante entre N participantes vivos, retornando vencedor + ID da string de resultado + detalhe (ex.: carta/dados). Modulo novo src/prova_variants.c/.h, sem render. Marque o que e inferencia.

---

```c
/* ===== src/prova_variants.h ===== */
#ifndef BBB_PROVA_VARIANTS_H
#define BBB_PROVA_VARIANTS_H

#include <stdint.h>
#include <stddef.h>

typedef enum {
    PROVA_VARIANT_TRAIT = 0,        /* String 198: "quem se considerou mais [trait]" (inferencia) */
    PROVA_VARIANT_BALL,             /* String 81/199: "Escolha uma das bolas" / "quem pegou a" */
    PROVA_VARIANT_CHARACTER,        /* String 82/200: "Escolha um personagem" / "quem representou o personagem:" */
    PROVA_VARIANT_CARD,             /* String 83/201: "Escolha uma carta" / "quem pegou a seguinte carta:" + 202-213 */
    PROVA_VARIANT_DICE,             /* String 84/214-215: "Escolha um trio de dados" / "menor/maior número de pontos" */
    PROVA_VARIANT_BALLOON,          /* String 85/216: "Escolha um balão" / "encontrou a coroa dentro do balão" */
    PROVA_VARIANT_CHESS,            /* String 86/217: "Escolha uma peça de xadrez" / "encontrou o Rei" */
    PROVA_VARIANT_CHEST,            /* String 87/218: "Escolha um baú" / "encontrou a coroa dentro do baú" */
    PROVA_VARIANT_SHELL,            /* String 88/219: "Escolha uma concha" / "encontrou a pérola dentro da concha" */
    PROVA_VARIANT_COUNT
} ProvaVariant;

typedef enum {
    PROVA_DETAIL_NONE = 0,
    PROVA_DETAIL_TRAIT,             /* trait string ID 90-101 (inferencia) */
    PROVA_DETAIL_CARD,              /* card value 1-12 (Ás=1 ... Dama=12) -> strings 202-213 */
    PROVA_DETAIL_DICE_SUM,          /* sum 3-18, detail_extra: 0=lowest(214), 1=highest(215) */
    PROVA_DETAIL_FOUND              /* 0/1: found crown/king/pearl */
} ProvaDetailType;

typedef struct {
    int winner_idx;                 /* index in alive_participants array [0..alive_count-1] */
    int winner_participant_id;      /* actual participant ID from alive_participants[winner_idx] */
    int result_string_id;           /* 198,199,200,201,214,215,216,217,218,219 */
    ProvaDetailType detail_type;
    int detail_value;               /* trait ID, card value 1-12, dice sum 3-18, or 1 for found */
    int detail_extra;               /* for dice: 0=lowest(214), 1=highest(215); for trait: trait string ID */
    char detail_str[64];            /* human readable: "Ás", "soma 10 (menor)", "coroa", "Rei", "pérola" */
} ProvaVariantResult;

/* Executa uma variante determinística.
 * alive_participants: array de IDs de participantes vivos (indices no GameState)
 * alive_count: número de participantes vivos
 * seed: seed base para esta variante (será misturada com variant index) */
ProvaVariantResult prova_variant_run(ProvaVariant variant, uint32_t seed,
                                     const int *alive_participants, int alive_count);

/* Executa todas as variantes de uma vez (para seleção/teste).
 * out_results: array de PROVA_VARIANT_COUNT elementos */
void prova_variant_run_all(uint32_t base_seed, const int *alive_participants, int alive_count,
                           ProvaVariantResult *out_results);

/* Retorna o ID da string de prompt (81-88) para a variante */
int prova_variant_prompt_string_id(ProvaVariant variant);

/* Retorna o ID da string de resultado base (198-219) para a variante.
 * Para dados, detail_extra=0 -> 214 (menor), 1 -> 215 (maior). */
int prova_variant_result_string_id(ProvaVariant variant, int detail_extra);

/* Nome da variante para debug */
const char *prova_variant_name(ProvaVariant variant);

#endif /* BBB_PROVA_VARIANTS_H */

/* ===== src/prova_variants.c ===== */
#include "prova_variants.h"
#include <string.h>
#include <assert.h>

/* SplitMix64 - determinístico, rápido, boa qualidade */
static uint64_t pv_rng_state;

static inline uint64_t pv_rng_next64(void) {
    uint64_t z = (pv_rng_state += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}
static inline uint32_t pv_rng_next32(void) { return (uint32_t)pv_rng_next64(); }
static inline int pv_rng_range(int min, int max) {
    return min + (int)(pv_rng_next32() % (uint32_t)(max - min + 1));
}

static void pv_rng_seed(uint32_t seed, ProvaVariant variant, int alive_count) {
    pv_rng_state = (uint64_t)seed
                 + (uint64_t)variant * 0x9e3779b97f4a7c15ULL
                 + (uint64_t)alive_count * 0xbf58476d1ce4e5b9ULL;
}

/* Tamanhos de pool (inferencia: não estão nas strings originais) */
#define PV_BALL_POOL        10
#define PV_CHARACTER_POOL   12
#define PV_BALLOON_POOL      8
#define PV_CHESS_POOL        6  /* 6 peças: Rei, Dama, Torre, Bispo, Cavalo, Peão */
#define PV_CHEST_POOL        6
#define PV_SHELL_POOL        8

static const char *pv_card_names[13] = {
    "", "Ás", "Dois", "Três", "Quatro", "Cinco", "Seis",
    "Sete", "Oito", "Nove", "Dez", "Valete", "Dama"
};
static const int pv_card_string_ids[13] = {
    0, 202,203,204,205,206,207,208,209,210,211,212,213
};
static const char *pv_trait_names[12] = {
    "Feliz", "Mau-Humorado", "Triste", "Conversador", "Dorminhoco",
    "Desconfiado", "Calado", "Paquerador", "Piadista", "Chorão", "Guloso", "Estrategista"
};
static const int pv_trait_string_ids[12] = { 90,91,92,93,94,95,96,97,98,99,100,101 };

ProvaVariantResult prova_variant_run(ProvaVariant variant, uint32_t seed,
                                     const int *alive_participants, int alive_count) {
    ProvaVariantResult res = {0};
    assert(alive_participants && alive_count > 0 && alive_count <= 16);
    assert(variant >= 0 && variant < PROVA_VARIANT_COUNT);

    pv_rng_seed(seed, variant, alive_count);
    res.winner_idx = 0;
    res.winner_participant_id = alive_participants[0];

    switch (variant) {
        case PROVA_VARIANT_TRAIT: { /* (inferencia) */
            int trait = pv_rng_range(0, 11); /* 0-11 -> strings 90-101 */
            int best_score = -1;
            for (int i = 0; i < alive_count; ++i) {
                int score = pv_rng_range(1, 100); /* valor do traço para este participante */
                if (score > best_score) {
                    best_score = score;
                    res.winner_idx = i;
                    res.winner_participant_id = alive_participants[i];
                }
            }
            res.result_string_id = 198;
            res.detail_type = PROVA_DETAIL_TRAIT;
            res.detail_value = trait;
            res.detail_extra = pv_trait_string_ids[trait];
            snprintf(res.detail_str, sizeof(res.detail_str), "%s", pv_trait_names[trait]);
            break;
        }
        case PROVA_VARIANT_BALL: {
            int winning_ball = pv_rng_range(0, PV_BALL_POOL - 1);
            for (int i = 0; i < alive_count; ++i) {
                int pick = pv_rng_range(0, PV_BALL_POOL - 1);
                if (pick == winning_ball) {
                    res.winner_idx = i;
                    res.winner_participant_id = alive_participants[i];
                    break; /* primeiro que pegou a bola vencedora */
                }
            }
            res.result_string_id = 199;
            res.detail_type = PROVA_DETAIL_FOUND;
            res.detail_value = 1;
            snprintf(res.detail_str, sizeof(res.detail_str), "bola %d", winning_ball + 1);
            break;
        }
        case PROVA_VARIANT_CHARACTER: {
            int winning_char = pv_rng_range(0, PV_CHARACTER_POOL - 1);
            for (int i = 0; i < alive_count; ++i) {
                int pick = pv_rng_range(0, PV_CHARACTER_POOL - 1);
                if (pick == winning_char) {
                    res.winner_idx = i;
                    res.winner_participant_id = alive_participants[i];
                    break;
                }
            }
            res.result_string_id = 200;
            res.detail_type = PROVA_DETAIL_FOUND;
            res.detail_value = 1;
            snprintf(res.detail_str, sizeof(res.detail_str), "personagem %d", winning_char + 1);
            break;
        }
        case PROVA_VARIANT_CARD: {
            /* Baralho de 12 cartas (Ás a Dama), embaralhado, distribui até alive_count (máx 12) */
            int deck[12] = {1,2,3,4,5,6,7,8,9,10,11,12};
            for (int i = 11; i > 0; --i) {
                int j = pv_rng_range(0, i);
                int tmp = deck[i]; deck[i] = deck[j]; deck[j] = tmp;
            }
            int best_card = 0;
            for (int i = 0; i < alive_count && i < 12; ++i) {
                int card = deck[i];
                if (card > best_card) { /* Dama(12) vence Ás(1) */
                    best_card = card;
                    res.winner_idx = i;
                    res.winner_participant_id = alive_participants[i];
                }
            }
            res.result_string_id = 201;
            res.detail_type = PROVA_DETAIL_CARD;
            res.detail_value = best_card;
            res.detail_extra = pv_card_string_ids[best_card];
            snprintf(res.detail_str, sizeof(res.detail_str), "%s", pv_card_names[best_card]);
            break;
        }
        case PROVA_VARIANT_DICE: {
            int mode = pv_rng_range(0, 1); /* 0=menor (214), 1=maior (215) */
            int best_sum = (mode == 0) ? 19 : 2; /* 3d6: 3-18 */
            for (int i = 0; i < alive_count; ++i) {
                int d1 = pv_rng_range(1,6), d2 = pv_rng_range(1,6), d3 = pv_rng_range(1,6);
                int sum = d1 + d2 + d3;
                if ((mode == 0 && sum < best_sum) || (mode == 1 && sum > best_sum)) {
                    best_sum = sum;
                    res.winner_idx = i;
                    res.winner_participant_id = alive_participants[i];
                }
            }
            res.result_string_id = (mode == 0) ? 214 : 215;
            res.detail_type = PROVA_DETAIL_DICE_SUM;
            res.detail_value = best_sum;
            res.detail_extra = mode;
            snprintf(res.detail_str, sizeof(res.detail_str), "soma %d (%s)", best_sum,
                     mode == 0 ? "menor" : "maior");
            break;
        }
        case PROVA_VARIANT_BALLOON: {
            int crown_balloon = pv_rng_range(0, PV_BALLOON_POOL - 1);
            for (int i = 0; i < alive_count; ++i) {
                int pick = pv_rng_range(0, PV_BALLOON_POOL - 1);
                if (pick == crown_balloon) {
                    res.winner_idx = i;
                    res.winner_participant_id = alive_participants[i];
                    break;
                }
            }
            res.result_string_id = 216;
            res.detail_type = PROVA_DETAIL_FOUND;
            res.detail_value = 1;
            snprintf(res.detail_str, sizeof(res.detail_str), "coroa");
            break;
        }
        case PROVA_VARIANT_CHESS: {
            int king_piece = pv_rng_range(0, PV_CHESS_POOL - 1); /* 0=Rei (inferencia) */
            for (int i = 0; i < alive_count; ++i) {
                int pick = pv_rng_range(0, PV_CHESS_POOL - 1);
                if (pick == king_piece) {
                    res.winner_idx = i;
                    res.winner_participant_id = alive_participants[i];
                    break;
                }
            }
            res.result_string_id = 217;
            res.detail_type = PROVA_DETAIL_FOUND;
            res.detail_value = 1;
            snprintf(res.detail_str, sizeof(res.detail_str), "Rei");
            break;
        }
        case PROVA_VARIANT_CHEST: {
            int crown_chest = pv_rng_range(0, PV_CHEST_POOL - 1);
            for (int i = 0; i < alive_count; ++i) {
                int pick = pv_rng_range(0, PV_CHEST_POOL - 1);
                if (pick == crown_chest) {
                    res.winner_idx = i;
                    res.winner_participant_id = alive_participants[i];
                    break;
                }
            }
            res.result_string_id = 218;
            res.detail_type = PROVA_DETAIL_FOUND;
            res.detail_value = 1;
            snprintf(res.detail_str, sizeof(res.detail_str), "coroa");
            break;
        }
        case PROVA_VARIANT_SHELL: {
            int pearl_shell = pv_rng_range(0, PV_SHELL_POOL - 1);
            for (int i = 0; i < alive_count; ++i) {
                int pick = pv_rng_range(0, PV_SHELL_POOL - 1);
                if (pick == pearl_shell) {
                    res.winner_idx = i;
                    res.winner_participant_id = alive_participants[i];
                    break;
                }
            }
            res.result_string_id = 219;
            res.detail_type = PROVA_DETAIL_FOUND;
            res.detail_value = 1;
            snprintf(res.detail_str, sizeof(res.detail_str), "pérola");
            break;
        }
        default:
            assert(0 && "variante inválida");
    }
    return res;
}

void prova_variant_run_all(uint32_t base_seed, const int *alive_participants, int alive_count,
                           ProvaVariantResult *out_results) {
    for (int v = 0; v < PROVA_VARIANT_COUNT; ++v) {
        out_results[v] = prova_variant_run((ProvaVariant)v, base_seed, alive_participants, alive_count);
    }
}

int prova_variant_prompt_string_id(ProvaVariant variant) {
    static const int ids[PROVA_VARIANT_COUNT] = {
        0,  /* TRAIT não tem prompt 81-88 */
        81, 82, 83, 84, 85, 86, 87, 88
    };
    return (variant >= 0 && variant < PROVA_VARIANT_COUNT) ? ids[variant] : 0;
}

int prova_variant_result_string_id(ProvaVariant variant, int detail_extra) {
    switch (variant) {
        case PROVA_VARIANT_TRAIT:   return 198;
        case PROVA_VARIANT_BALL:    return 199;
        case PROVA_VARIANT_CHARACTER: return 200;
        case PROVA_VARIANT_CARD:    return 201;
        case PROVA_VARIANT_DICE:    return detail_extra ? 215 : 214;
        case PROVA_VARIANT_BALLOON: return 216;
        case PROVA_VARIANT_CHESS:   return 217;
        case PROVA_VARIANT_CHEST:   return 218;
        case PROVA_VARIANT_SHELL:   return 219;
        default: return 0;
    }
}

const char *prova_variant_name(ProvaVariant variant) {
    static const char *names[PROVA_VARIANT_COUNT] = {
        "TRAIT (inferencia)", "BALL", "CHARACTER", "CARD", "DICE",
        "BALLOON", "CHESS", "CHEST", "SHELL"
    };
    return (variant >= 0 && variant < PROVA_VARIANT_COUNT) ? names[variant] : "UNKNOWN";
}

/* ===== SELFTEST (compile com -DBBB_SELFTEST_PROVA_VARIANTS) ===== */
#ifdef BBB_SELFTEST_PROVA_VARIANTS
#include <stdio.h>

static void test_determinism(void) {
    int alive[] = {0,1,2,3,4};
    ProvaVariantResult r1, r2;
    for (int v = 0; v < PROVA_VARIANT_COUNT; ++v) {
        r1 = prova_variant_run((ProvaVariant)v, 0xC0FFEE, alive, 5);
        r2 = prova_variant_run((ProvaVariant)v, 0xC0FFEE, alive, 5);
        assert(r1.winner_idx == r2.winner_idx);
        assert(r1.result_string_id == r2.result_string_id);
        assert(r1.detail_value == r2.detail_value);
        assert(strcmp(r1.detail_str, r2.detail_str) == 0);
    }
    printf("test_determinism OK\n");
}

static void test_winner_in_range(void) {
    int alive[] = {10,20,30};
    for (int v = 0; v < PROVA_VARIANT_COUNT; ++v) {
        ProvaVariantResult r = prova_variant_run((ProvaVariant)v, 0xBADFOOD, alive, 3);
        assert(r.winner_idx >= 0 && r.winner_idx < 3);
        assert(r.winner_participant_id == alive[r.winner_idx]);
    }
    printf("test_winner_in_range OK\n");
}

static void test_result_string_ids(void) {
    int alive[] = {1,2};
    assert(prova_variant_run(PROVA_VARIANT_TRAIT, 1, alive, 2).result_string_id == 198);
    assert(prova_variant_run(PROVA_VARIANT_BALL, 1, alive, 2).result_string_id == 199);
    assert(prova_variant_run(PROVA_VARIANT_CHARACTER, 1, alive, 2).result_string_id == 200);
    assert(prova_variant_run(PROVA_VARIANT_CARD, 1, alive, 2).result_string_id == 201);
    ProvaVariantResult rd = prova_variant_run(PROVA_VARIANT_DICE, 1, alive, 2);
    assert(rd.result_string_id == 214 || rd.result_string_id == 215);
    assert(rd.detail_extra == (rd.result_string_id == 215));
    assert(prova_variant_run(PROVA_VARIANT_BALLOON, 1, alive, 2).result_string_id == 216);
    assert(prova_variant_run(PROVA_VARIANT_CHESS, 1, alive, 2).result_string_id == 217);
    assert(prova_variant_run(PROVA_VARIANT_CHEST, 1, alive, 2).result_string_id == 218);
    assert(prova_variant_run(PROVA_VARIANT_SHELL, 1, alive, 2).result_string_id == 219);
    printf("test_result_string_ids OK\n");
}

static void test_card_detail_range(void) {
    int alive[] = {0,1,2,3,4,5,6,7,8,9,10,11,12};
    for (int seed = 0; seed < 100; ++seed) {
        ProvaVariantResult r = prova_variant_run(PROVA_VARIANT_CARD, seed, alive, 13);
        assert(r.detail_value >= 1 && r.detail_value <= 12);
        assert(r.detail_extra == pv_card_string_ids[r.detail_value]);
        assert(strcmp(r.detail_str, pv_card_names[r.detail_value]) == 0);
    }
    printf("test_card_detail_range OK\n");
}

static void test_dice_detail_range(void) {
    int alive[] = {0,1,2,3};
    for (int seed = 0; seed < 100; ++seed) {
        ProvaVariantResult r = prova_variant_run(PROVA_VARIANT_DICE, seed, alive, 4);
        assert(r.detail_value >= 3 && r.detail_value <= 18);
        assert(r.detail_extra == 0 || r.detail_extra == 1);
        assert(r.result_string_id == (r.detail_extra ? 215 : 214));
    }
    printf("test_dice_detail_range OK\n");
}

static void test_run_all(void) {
    int alive[] = {5,6,7};
    ProvaVariantResult results[PROVA_VARIANT_COUNT];
    prova_variant_run_all(0xDEADBEEF, alive, 3, results);
    for (int v = 0; v < PROVA_VARIANT_COUNT; ++v) {
        ProvaVariantResult single = prova_variant_run((ProvaVariant)v, 0xDEADBEEF, alive, 3);
        assert(results[v].winner_idx == single.winner_idx);
        assert(results[v].result_string_id == single.result_string_id);
    }
    printf("test_run_all OK\n");
}

static void test_prompt_and_result_ids(void) {
    assert(prova_variant_prompt_string_id(PROVA_VARIANT_BALL) == 81);
    assert(prova_variant_prompt_string_id(PROVA_VARIANT_SHELL) == 88);
    assert(prova_variant_result_string_id(PROVA_VARIANT_TRAIT, 0) == 198);
    assert(prova_variant_result_string_id(PROVA_VARIANT_DICE, 0) == 214);
    assert(prova_variant_result_string_id(PROVA_VARIANT_DICE, 1) == 215);
    printf("test_prompt_and_result_ids OK\n");
}

int main(void) {
    test_determinism();
    test_winner_in_range();
    test_result_string_ids();
    test_card_detail_range();
    test_dice_detail_range();
    test_run_all();
    test_prompt_and_result_ids();
    printf("ALL SELFTESTS PASSED\n");
    return 0;
}
#endif /* BBB_SELFTEST_PROVA_VARIANTS */
