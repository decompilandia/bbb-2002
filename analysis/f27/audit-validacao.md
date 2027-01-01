# frente 27 - audit-validacao (beam)

TAREFA: auditar audit: id fora de faixa, NULL, contagem inconsistente.

---

Nenhum bug concreto encontrado em `audit.c` nas categorias pedidas: não há id fora dos 12 slots, dereferência de NULL não protegida, NaN/infinito, índice fora de buffer ou contagem inconsistente no código atual; as validações de `NULL`, limites e contagens já são consistentes.

| Bug | Cenário | Correção mínima em C |
|---|---|---|
| Nenhum bug concreto | `audit_run` atual trata `NULL`, limites e contagens de forma consistente | Sem alteração |

Teste headless para `--selftest`: não aplicável, pois não há correção a provar.
