# Auditoria de relações sociais

## Evidências (funções/linhas aproximadas)

| Função | Linhas | Evidência |
|---|---:|---|
| `relations_try_form_alliance` | 17-24 | Só seta `allied[a][b]`/`allied[b][a]` para `true`; nunca remove aliança quando a afinidade cai. |
| `relations_reset` | 35-42 | Zera `allied` e preenche `affinity` com `RELATIONS_DEFAULT_AFFINITY`; não reavalia alianças iniciais. |
| `relations_set_affinity` / `relations_add_affinity` | 53-66 | Atualizam apenas `a -> b`; a reciprocidade depende de chamadas externas. |
| `relations_conversation` | 68-73 | Único ponto que atualiza os dois sentidos de forma simétrica. |
| `relations_vote_paredao` | 75-96 | Escolhe o nomeado de menor afinidade; empate por menor id; não considera aliança, `apaixonado` ou `brigados`. |
| `relations_choose_vote` / `relations_cast_vote` / `relations_cast_paredao_vote` | 98-108 | São aliases idênticos de `relations_vote_paredao`; não registram nem contabilizam voto. |
| `relations_form_alliance` | 110-115 | Força aliança sem validar afinidade recíproca. |
| `relations_are_allied` | 117-120 | Exige reciprocidade, mas não verifica se a afinidade ainda sustenta a aliança. |
| `relations_break_alliance` | 122-126 | Remove aliança, mas só é chamada externamente. |

Observação: em `relations.c` não há leitura nem escrita de campos equivalentes a `apaixonado` ou `brigados`; apenas `affinity` e `allied` são usados (inferência: esses estados não estão modelados no fluxo atual).

## Gaps ordenados por impacto jogável

1. **Voto não é persistido/contabilizado** — `relations_vote_paredao` e seus aliases apenas retornam um id; não há tally, histórico ou resultado de paredão. Impacto: alto.
2. **Aliança não se dissolve** — `relations_try_form_alliance` só cria aliança; afinidade pode cair sem romper vínculo. Impacto: alto.
3. **`apaixonado` e `brigados` não existem no fluxo** — não há campos, predicados ou efeitos no voto/aliança. Impacto: alto (inferência).
4. **Aliança manual sem validação** — `relations_form_alliance` cria vínculo mesmo com afinidade baixa. Impacto: médio.
5. **Empate determinístico por menor id** — pode gerar comportamento previsível/explorável. Impacto: médio/baixo.
6. **Reset não reavalia alianças iniciais** — se `RELATIONS_DEFAULT_AFFINITY` estiver acima do limiar, o estado inicial pode ficar inconsistente. Impacto: médio.
7. **Autoafinidade permitida** — `relations_set_affinity(a, a, ...)` é aceito, embora não seja usado pelo voto. Impacto: baixo.
8. **Validação limitada de `count`** — apenas `count <= 0` e `nominees == NULL` são tratados; não há proteção contra contagem maior que o array fornecido. Impacto: baixo.

## Patch C mínimo pronto para aplicar

```diff
--- a/relations.c
+++ b/relations.c
@@ -17,10 +17,14 @@ static void relations_try_form_alliance(int a, int b) {
     if (a == b || !relations_valid_id(a) || !relations_valid_id(b)) return;
-    if (g_relations.affinity[a][b] >= RELATIONS_ALLIANCE_THRESHOLD &&
-        g_relations.affinity[b][a] >= RELATIONS_ALLIANCE_THRESHOLD) {
+    if (g_relations.affinity[a][b] >= RELATIONS_ALLIANCE_THRESHOLD &&
+        g_relations.affinity[b][a] >= RELATIONS_ALLIANCE_THRESHOLD) {
         g_relations.allied[a][b] = true;
         g_relations.allied[b][a] = true;
+    } else {
+        g_relations.allied[a][b] = false;
+        g_relations.allied[b][a] = false;
     }
 }
@@ -82,6 +86,7 @@ int relations_vote_paredao(int voter, const int *nominees, int count) {
         int nominee = nominees[i];
         if (!relations_valid_id(nominee) || nominee == voter) continue;
+        if (relations_are_allied(voter, nominee)) continue;
 
         int affinity = relations_get_affinity(voter, nominee);
         if (first || affinity < chosen_affinity ||
```

Efeito do patch:
- Alianças passam a ser reavaliadas quando a afinidade muda: se qualquer sentido cair abaixo do limiar, o vínculo é removido.
- O voto evita nomeados aliados ao votante; se todos forem aliados, mantém o comportamento anterior de retornar `-1` (inferência: fallback pode ser adicionado depois sem quebrar a API).

## Teste headless proposto

```c
#include <assert.h>
#include <stdio.h>
#include "relations.h"

int main(void) {
    assert(relations_init());

    relations_set_affinity(0, 1, 80);
    relations_set_affinity(1, 0, 80);
    assert(relations_are_allied(0, 1));

    relations_set_affinity(1, 0, 10);
    assert(!relations_are_allied(0, 1));

    relations_conversation(2, 3, 5);
    assert(relations_get_affinity(2, 3) == RELATIONS_DEFAULT_AFFINITY + 5);
    assert(relations_get_affinity(3, 2) == RELATIONS_DEFAULT_AFFINITY + 5);

    int nominees[] = { 1, 2, 3 };
    relations_set_affinity(0, 1, -50);
    relations_set_affinity(0, 2, -10);
    relations_set_affinity(0, 3, -10);
    assert(relations_vote_paredao(0, nominees, 3) == 1);

    relations_reset();
    assert(relations_get_affinity(0, 1) == RELATIONS_DEFAULT_AFFINITY);
    assert(!relations_are_allied(0, 1));

    relations_shutdown();
    printf("relations_headless_test: OK\n");
    return 0;
}
```

Compilação sugerida:

```sh
cc -std=c11 -Wall -Wextra -Werror relations.c relations_headless_test.c -o relations_headless_test && ./relations_headless_test
```