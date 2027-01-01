# Auditoria de `publicvote`

## Evidências

- `publicvote_run` valida `nominees`, `count` entre 2 e 8, unicidade, não negatividade e `weights` finitos/não negativos.
- Os percentuais são calculados por resto maior:
  - `raw[i] = rng_next() * (1.0 / (weight + 1.0))`
  - `ideal[i] = raw[i] / sum_raw * 100.0`
  - `base[i] = (int)ideal[i]`, com clamp para `[0, 100]`
  - `extra = 100 - sum_base`
  - ordenação de `remainder[]` em ordem decrescente, com desempate por índice menor quando `remainder[b] == remainder[a] && b < a`
  - distribuição de `extra` para os maiores restos
- Após a distribuição, há uma correção final:
  - `difference = 100 - total`
  - `base[0] += difference`, com clamp em `[0, 100]`
- `publicvote_eliminated` seleciona o maior percentual:
  - `if (g_percents[i] > g_percents[best_index])`

## Gaps ordenados por impacto jogável

1. **Eliminação invertida — crítico**  
   `publicvote_eliminated` retorna o participante com **maior** percentual. Em voto público, a eliminação deve ser do **menor** percentual. Isso elimina o favorito em vez do menos votado.

2. **Correção final pode quebrar a soma de 100% — alto**  
   A correção `base[0] += difference` concentra todo erro residual em um único participante. Se `difference` for grande ou houver clamp, o total pode deixar de ser 100 e o percentual do primeiro participante pode ser distorcido.

3. **Empate na eliminação não tem regra explícita — médio**  
   O uso de `>` mantém o primeiro índice em caso de empate no maior percentual. Após corrigir para menor, o mesmo comportamento manterá o primeiro índice em empate no menor percentual. Isso é determinístico, mas a regra de desempate não está documentada.  
   *Inferência:* se o jogo exigir desempate por ID do participante ou por ordem de nomeação, a implementação atual não garante isso.

4. **Semântica de `weights` possivelmente invertida — médio/alto, inferência**  
   `factor = 1.0 / (weight + 1.0)` faz com que maior `weight` reduza o percentual. Se `weights` representam apoio público, o comportamento esperado seria multiplicação, não divisão. Não há evidência suficiente no código para confirmar a intenção.

5. **`g_initialized` não é verificado em `publicvote_run` — baixo**  
   `publicvote_run` pode executar mesmo sem `publicvote_init`. O impacto jogável é baixo, mas a API fica menos robusta.

6. **Validação não impede percentuais extremos por arredondamento — baixo**  
   O clamp individual em `[0, 100]` protege valores isolados, mas a soma final depende da correção residual, que é o ponto mais frágil.

## Patch C mínimo pronto para aplicar

```diff
--- a/publicvote.c
+++ b/publicvote.c
@@ -150,16 +150,7 @@ bool publicvote_run(uint32_t seed, const int *nominees, int count, const float *w
     int total = 0;
     for (int i = 0; i < count; i++) {
         total += base[i];
     }
-    int difference = 100 - total;
-    if (difference != 0 && count > 0) {
-        base[0] += difference;
-        if (base[0] < 0) {
-            base[0] = 0;
-        }
-        if (base[0] > 100) {
-            base[0] = 100;
-        }
-    }
+    /* O método do maior resto já deve fechar 100; evitar correção concentrada em base[0]. */
 
     for (int i = 0; i < count; i++) {
         if (base[i] < 0) {
@@ -210,7 +201,7 @@ int publicvote_eliminated(void)
 
     int best_index = 0;
     for (int i = 1; i < g_count; i++) {
-        if (g_percents[i] > g_percents[best_index]) {
+        if (g_percents[i] < g_percents[best_index]) {
             best_index = i;
         }
     }
```

Observação: o desempate permanece no primeiro participante com o menor percentual, por consistência com o comportamento anterior para o maior percentual.

## Teste headless proposto

```c
#include <assert.h>
#include <stdio.h>
#include "publicvote.h"

int main(void)
{
    publicvote_init();

    int nominees[] = { 10, 20, 30 };
    assert(publicvote_run(12345u, nominees, 3, NULL));
    assert(publicvote_count() == 3);

    int sum = 0;
    for (int i = 0; i < 3; i++) {
        int p = publicvote_percent(nominees[i]);
        assert(p >= 0 && p <= 100);
        sum += p;
    }
    assert(sum == 100);

    int eliminated = publicvote_eliminated();
    int eliminated_percent = publicvote_percent(eliminated);
    for (int i = 0; i < 3; i++) {
        assert(publicvote_percent(nominees[i]) >= eliminated_percent);
    }

    assert(!publicvote_run(NULL, nominees, 3, NULL));
    assert(!publicvote_run(1u, nominees, 1, NULL));
    assert(!publicvote_run(1u, nominees, 9, NULL));

    publicvote_shutdown();
    printf("publicvote_headless: OK\n");
    return 0;
}
```

Critérios adicionais recomendados para o teste:
- Executar `publicvote_run` com várias seeds e validar sempre `sum == 100`.
- Validar que `publicvote_eliminated` sempre retorna um participante cujo percentual é o mínimo.
- Em caso de empate no mínimo, validar que o retornado é o primeiro da ordem de `nominees`.