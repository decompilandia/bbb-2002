#ifndef BBB_FINAL_RANKING_H
#define BBB_FINAL_RANKING_H

/* Ranking da final com 3 participantes: STRING 64 "O Vencedor foi:" e
 * 220/221/222 (1o/2o/3o lugar do jogador), 223 (eliminado). */
typedef struct {
    int ordered_ids[3];
    int ordered_percents[3];
    int winner_id;
    int winner_percent;
    int player_place;   /* 1..3, ou 0 se nao finalista */
    int line_ids[2];    /* [0]=64, [1]=220/221/222/223 */
} FinalThreeResult;

int final_three_resolve(const int ids[3], const int percents[3],
                        int player_id, FinalThreeResult *out);
int final_ranking_build_for_current_final(FinalThreeResult *fr);
int final_ranking_selftest(void);

#endif
