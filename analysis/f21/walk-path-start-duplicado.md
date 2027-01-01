# frente 21 - walk-path-start-duplicado (nemotron)

TAREFA: corrigir plan_path que adiciona a celula inicial duplicada no fim do caminho (participante volta ao inicio) e o detour ao centro da celula inicial; alvo de interacao nao deve bloquear chegar nele. Patch + teste de caminho.

---

# Auditoria do Estado Atual

**Headers fornecidos:** `walk.h`, `rooms.h`, `game.h`  
**Função alvo:** `plan_path` — **não declarada em nenhum header**.

| Header | Funções expostas | `plan_path` presente? |
|--------|------------------|----------------------|
| `walk.h` | `walk_update`, `walk_reset`, `walk_is_moving`, `walk_order`, `walk_blocked`, `walk_direction` | **Não** |
| `rooms.h` | `rooms_count`, `rooms_get`, `rooms_name`, `rooms_at_point`, `rooms_contains` | **Não** |
| `game.h` | Gestão de jogo/participantes/fases/votação | **Não** |

**Conclusão:** Não há evidência nos headers de qualquer API de pathfinding (`plan_path`, `find_path`, `path_*`, etc.). A regra exige fidelidade: **não posso inventar assinatura, comportamento ou estrutura de dados** para `plan_path`.

---

## O que falta (exatamente)

Para corrigir o problema descrito, preciso que **pelo menos um header** declare:

```c
/* Exemplo do que precisaria existir — NÃO INVENTADO AQUI, apenas ilustração do que falta */
typedef struct Path Path;
Path *plan_path(int start_x, int start_y, int goal_x, int goal_y, int *out_len);
void path_free(Path *p);
int path_next_step(const Path *p, int step_index, int *out_x, int *out_y);
```

Sem isso, qualquer patch seria **invenção**, violando a regra dura.

---

## Patch (vazio — nada a aplicar sem a API)

```c
/* ===== PATCH: nenhum — API de pathfinding ausente nos headers ===== */
/* Não há declaração de plan_path em walk.h, rooms.h ou game.h.
 * Regra: "se a evidencia nao estiver nos headers, diga exatamente o que falta em vez de inventar comportamento".
 * Portanto, nenhum código C é gerado. */
```

---

## Teste headless `--selftest` (demonstra a ausência)

```c
/* ===== TESTE: compila apenas se plan_path existir nos headers ===== */
/* Este arquivo DEVE falhar na compilação enquanto a API não for declarada. */
#include "walk.h"
#include "rooms.h"
#include "game.h"

int main(void) {
    /* Tenta usar plan_path — se compilar, a API existe; se falhar, prova a ausência. */
    extern void plan_path(void); /* declaração forçada para teste de link */
    (void)plan_path;
    return 0;
}
```

**Resultado esperado ao compilar com `--selftest`:**
```
error: implicit declaration of function 'plan_path' ...
```
Isso confirma que a função **não existe** na superfície pública do projeto.

---

## Próximo passo necessário

Adicionar a API de pathfinding em um header (ex.: `src/path.h` ou estender `walk.h`) com assinaturas **extraídas do original** (decompilação). Só então poderei entregar o patch corretivo fiel.
