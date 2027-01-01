# Relatório — `relations.c` (Rodada 34)

## 1. O que já funciona de verdade

- Estado global de relações com inicialização, reset e shutdown.
- Matriz de afinidade com limites (`RELATIONS_MIN_AFFINITY`/`RELATIONS_MAX_AFFINITY`) e clamp.
- `relations_conversation()` aumenta afinidade mútua de forma simétrica.
- Formação automática de aliança quando a afinidade mútua atinge `RELATIONS_ALLIANCE_THRESHOLD`.
- API manual de aliança: formar, consultar e romper.
- Voto no paredão determinístico: escolhe o indicado com menor afinidade do votante; empate por menor ID.
- Aliases de voto (`relations_choose_vote`, `relations_cast_vote`, `relations_cast_paredao_vote`) delegam para a mesma implementação.

## 2. Lacunas concretas rumo a jogável completo

- Este módulo cobre apenas o grafo social; não cobre janela SDL, casa, participantes, paredão completo, áudio nem save (inferência: esses sistemas estão fora deste arquivo).
- A matriz `allied` é formada, mas o voto não usa alianças: não há voto combinado nem proteção explícita de aliados.
- Alianças não são reavaliadas/removidas quando a afinidade cai abaixo do limiar (inferência).
- Não há registro de votos, apuração, eliminação nem validação de indicados já eliminados.
- Não há decaimento de afinidade por tempo/eventos nem persistência de estado.
- As funções de voto são aliases idênticos; não há distinção entre voto individual e voto de aliança.

## 3. Patch exato e pequeno

Substituir `relations_vote_paredao` por uma versão que agrega a afinidade de toda a aliança do votante e escolhe o alvo menos querido pelo grupo. Aliados não são votados.

```c
int relations_vote_paredao(int voter, const int *nominees, int count) {
    if (!relations_valid_id(voter) || nominees == NULL || count <= 0) return -1;

    int allies[RELATIONS_MAX_PARTICIPANTS];
    int ally_count = 0;
    allies[ally_count++] = voter;

    for (int i = 0; i < RELATIONS_MAX_PARTICIPANTS; i++) {
        if (i != voter && relations_are_allied(voter, i)) {
            allies[ally_count++] = i;
        }
    }

    int chosen = -1;
    int chosen_score = 0;
    bool first = true;

    for (int i = 0; i < count; i++) {
        int nominee = nominees[i];
        if (!relations_valid_id(nominee)) continue;

        bool skip = false;
        for (int a = 0; a < ally_count; a++) {
            if (nominee == allies[a]) {
                skip = true;
                break;
            }
        }
        if (skip) continue;

        int score = 0;
        for (int a = 0; a < ally_count; a++) {
            score += relations_get_affinity(allies[a], nominee);
        }

        if (first || score < chosen_score ||
            (score == chosen_score && nominee < chosen)) {
            chosen = nominee;
            chosen_score = score;
            first = false;
        }
    }

    return first ? -1 : chosen;
}
```

## 4. Como testar headless

Criar um teste mínimo, por exemplo `test_relations.c`, incluindo `relations.h`, compilar com o comando existente e executar:

```sh
gcc -DBBB_SDL_STUB test_relations.c src/*.c -lm -ldl -o test_relations
./test_relations
```

Cenário sugerido:
- `relations_init()`;
- `relations_form_alliance(0, 1)`;
- definir afinidades de `0` e `1` para `2` negativas e para `3` neutras/positivas;
- chamar `relations_vote_paredao(0, (int[]){2, 3}, 2)`;
- esperar retorno `2`, pois a aliança combina as afinidades e escolhe o alvo com menor soma.