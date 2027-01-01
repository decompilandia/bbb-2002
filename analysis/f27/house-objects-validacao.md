# frente 27 - house-objects-validacao (nemotron)

TAREFA: auditar house_objects: objeto invalido, coordenadas fora, NULL.

---

**Auditoria: `house_objects.c` / `house_objects.h`**

**Resultado: NENHUM BUG CONCRETO ENCONTRADO.**

**Justificativa:**
1.  **`sprite = -1` (índices 16, 17):** Tipo `int` signed permite `-1` como sentinela válido ("sem sprite/render via TERRAIN"). Não é índice de buffer direto no struct; consumo deve checar `>= 0` (lógica original).
2.  **Coordenadas (x, y):** Todas dentro de 640x480 (max x=457, y=359).
3.  **`name`:** Todos literais de string não-NULL, tempo de vida estático.
4.  **`actions[8]`:** Inicializadores ≤ 8 elementos; restantes *zero-initialized* (C99 §6.7.9). Sem overflow.
5.  **`house_objects_count`:** Cálculo `sizeof` correto para array estático.
6.  **Alinhamento/Padding:** Padrão C, sem UB.

Nenhum `NULL`, NaN, infinito, índice fora do buffer, ID fora de slots (não aplicável aqui) ou estado corrompido detectado *apenas* neste código.
