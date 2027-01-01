# Auditoria de `src/pool.c`

## (A) Correções seguras implementáveis já

### 1. Overflow de `int` em `pool_area_contains`
- **Função/linha aprox.:** `pool_area_contains`, linhas ~16-19.
- **Cenário que quebra:** `area->x` próximo de `INT_MAX` e `area->w` positivo; `area->x + area->w` estoura `int`, causando UB e possível falso positivo/negativo em `px < area->x + area->w`.
- **Correção mínima sugerida:**
```c
#include <limits.h>

bool pool_area_contains(const PoolArea *area, int px, int py)
{
    if (!area || area->w <= 0 || area->h <= 0) return false;
    if (area->x > INT_MAX - area->w) return false;
    if (area->y > INT_MAX - area->h) return false;
    return px >= area->x && px < area->x + area->w &&
           py >= area->y && py < area->y + area->h;
}
```

### 2. `dt` inválido (`NaN`/`+inf`/`-inf`) em `pool_swim_update`
- **Função/linha aprox.:** `pool_swim_update`, linha ~33.
- **Cenário que quebra:** `dt = NaN` não satisfaz `dt < 0.0f`, então `state->seconds`, `needs->hygiene` e `needs->fun` podem virar `NaN`; `dt = +INFINITY` propaga infinito.
- **Correção mínima sugerida:**
```c
#include <math.h>

if (dt < 0.0f || !isfinite(dt)) dt = 0.0f;
```

### 3. Dimensões negativas aceitas em `pool_area_set`
- **Função/linha aprox.:** `pool_area_set`, linhas ~7-11.
- **Cenário que quebra:** `w < 0` ou `h < 0` cria área com estado inválido; embora `pool_area_contains` a rejeite, o estado armazenado permanece inconsistente para qualquer outro uso.
- **Correção mínima sugerida:**
```c
if (w < 0) w = 0;
if (h < 0) h = 0;
area->w = w;
area->h = h;
```

### 4. `state->seconds` inválido durante atualização
- **Função/linha aprox.:** `pool_swim_update`, linhas ~37-55.
- **Cenário que quebra:** estado construído sem `swim_state_reset()` pode ter `seconds = NaN`, negativo ou infinito; ao entrar na água, o valor inválido pode ser mantido ou propagado.
- **Correção mínima sugerida:**
```c
if (!isfinite(state->seconds) || state->seconds < 0.0f) {
    state->seconds = 0.0f;
}
if (!state->swimming) {
    state->seconds = 0.0f;
}
```

### 5. `needs` com `NaN`/`inf` não é normalizado
- **Função/linha aprox.:** `pool_swim_update`, linhas ~48-54.
- **Cenário que quebra:** `needs->hygiene` ou `needs->fun` inicialmente `NaN` não é corrigido pelos clamps, porque comparações com `NaN` são falsas.
- **Correção mínima sugerida:**
```c
if (!isfinite(needs->hygiene)) needs->hygiene = 0.0f;
if (!isfinite(needs->fun)) needs->fun = 0.0f;
```
Observação: aplicar antes do ganho, apenas se a política do projeto for normalizar estado inválido.

## (B) Hipóteses sem evidência

- **Dia/hora/ids fora de 12 slots:** não há no trecho fornecido variáveis, índices, slots, dia ou hora; não é possível auditar essa categoria em `src/pool.c` sem o restante do projeto.
- **Constantes de ganho:** `POOL_HYGIENE_GAIN_PER_SEC` e `POOL_FUN_GAIN_PER_SEC` não estão definidas neste arquivo; não há evidência de que sejam negativas, zero ou não finitas.
- **Campos não tratados de `Needs`:** `acceptance`, `hunger` e `sleep` não são alterados; pode ser intencional, mas não há evidência no trecho.
- **Thread safety/reentrância:** o código usa apenas estado passado por ponteiro; não há evidência de proteção ou necessidade dela.
- **`pool_selftest`:** as comparações exatas de `float` podem ser sensíveis ao ambiente, mas não há evidência de falha com as constantes reais do projeto.
- **Validação semântica de `area`:** não há evidência de que `pool_area_set` deva rejeitar `w == 0` ou `h == 0`; a regra atual os trata como área inválida em `pool_area_contains`, então mantê-los é compatível com a fidelidade.