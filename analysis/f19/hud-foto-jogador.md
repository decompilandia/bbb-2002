# frente 19 - hud-foto-jogador (nemotron)

TAREFA: HUD com foto do participante selecionado usando sprite GRAPH existente via artwork/graph, sem inventar sprite novo; se o indice da foto nao estiver evidenciado, pare e diga o que falta.

---

## (1) Auditoria curta

**Estado atual segundo os headers:**
- `hud.h` declara `hud_portrait_index(int selected)` mas **não há implementação nem evidência de como o `selected` (participant ID) mapeia para índice de retrato no artwork**.
- `artwork.h` expõe `artwork_portrait(int participant_index, int x, int y, int w, int h)` — espera `participant_index` (índice no array `participants[]` de `game.h`), não o `id` do participante.
- `game.h` tem `game_get_participant(int id)` que retorna `Participant*`, mas **não expõe função para obter o índice do array** (`participant_index`) a partir do `id`.
- `hud_render(int selected)` recebe `selected` como ID do participante (conforme `game.h`: `active_participant_id` é `int` ID).
- **Falta evidência**: como converter `participant ID` → `participant_index` (0..15) → índice de sprite/retrato no GRAPH/DAT. Sem isso, não é possível chamar `artwork_portrait` com fidelidade.

**O que falta exatamente:**
1. Função exposta em `game.h` para mapear `participant ID` → `participant_index` (ex.: `int game_get_participant_index(int id);`).
2. Confirmação de que `participant_index` == índice de retrato no artwork (ou função `hud_portrait_index` implementada com essa regra).
3. Dimensões padrão do retrato no HUD (largura/altura) — não definidas em `hud.h`.

---

## (2) Patch

**Não entrego patch** porque a evidência necessária não está nos headers. Implementar `hud_portrait_index` ou a chamada a `artwork_portrait` sem o mapeamento ID→índice seria inventar comportamento, violando a regra de fidelidade.

---

## (3) Teste headless

Não aplicável — item bloqueado pela evidência ausente.
