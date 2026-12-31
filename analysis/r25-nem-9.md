# Relatório de análise e reimplementação — BBB 2002 (decompilação)

## 1. Escopo

Este relatório cobre as funções renomeadas no bloco `0x004026a0`–`0x00402e20` e funções auxiliares chamadas por elas. Os nomes `FUN_...` foram preservados quando não havia mapeamento explícito. Offsets, constantes e tipos foram mantidos conforme o decompilado; interpretações de alto nível são marcadas como **(inferência)**.

Funções principais analisadas:

| Endereço | Nome mapeado | Tamanho | Papel |
|---|---:|---:|---|
| `0x004026a0` | `AttemptSecondaryAIAction` | 247 | Tenta ação secundária para um slot; se houver entidade próxima, desiste; caso contrário sorteia alvo e envia ação `0x2a`. |
| `0x004027a0` | `ReturnZero` | 5 | Retorna constante `0`. |
| `0x004027b0` | `ValidateOrApplyAction` | 194 | Escolhe a categoria de ação de menor custo/timer habilitada e executa uma ação concreta. |
| `0x00402880` | `ExecuteAIAction` | 532 | Executa uma categoria (`0..4`) de IA, monta lista de candidatos e envia uma ação sorteada. |
| `0x00402ab0` | `UnknownHelper00402ab0` | 89 | Candidato de ação `0x1b` → alvo `0x32`. |
| `0x00402b10` | `UnknownHelper00402b10` | 89 | Candidato de ação `0x1d` → alvo `0x30`. |
| `0x00402b70` | `UnknownHelper00402b70` | 138 | Candidato de ação `0x22` → alvo `0x36`, com bytes extras de sprite. |
| `0x00402c00` | `UnknownHelper00402c00` | 142 | Candidato de ação `0x25` → alvo = slot cujo sprite é `0x37`. |
| `0x00402c90` | `UnknownHelper00402c90` | 89 | Candidato de ação `0x19` → alvo `0x3a`. |
| `0x00402cf0` | `UnknownHelper00402cf0` | 201 | Candidato de ação `0x27`/`0x28` → alvo = slot com sprite `0x21`/`0x22`/`0x23`. |
| `0x00402dc0` | `UnknownHelper00402dc0` | 89 | Candidato de ação `0x24` → alvo `0x31`. |
| `0x00402e20` | `UnknownHelper00402e20` | 250 | Varredura de slots com sprites específicos; candidato de ação `0x27` (inferência). |

Funções chamadas, mas não fornecidas no trecho:

- `FUN_004202a0`
- `FUN_004238a0`
- `FUN_004378e0`
- `FUN_00402f20`
- `FUN_00403030`
- `FUN_004030a0`
- `FUN_00403100`
- `FUN_00403160`

---

## 2. Estruturas e globais inferidas

### 2.1 Estado global do jogo

`DAT_0044958c` parece ser um ponteiro para o estado global do jogo (inferência).

Campos usados:

| Offset | Tipo inferido | Uso |
|---:|---|---|
| `+0x38` | `int` | Quantidade de slots/entidades. |
| `+0x40` | `int **` / `void **` | Array de ponteiros para entidades, indexado por slot. |

### 2.2 Entidade

Ponteiro obtido por `state->entities[slot]`. Campos usados:

| Offset | Tipo | Uso |
|---:|---|---|
| `+0x08` | `short` | Tipo de sprite/objeto da entidade. |
| `+0x54` | `short` | Coordenada X (inferência). |
| `+0x56` | `short` | Coordenada Y (inferência). |
| `+0x1fc` | `int` | Custo/timer/limiar usado em decisões. |
| `+0x200` | `int` | Custo/timer/limiar usado em decisões. |
| `+0x204` | `int` | Custo/timer/limiar usado em decisões. |
| `+0x208` | `int` | Custo/timer/limiar usado em decisões. |
| `+0x20c` | `int` | Custo/timer/limiar usado em decisões. |

### 2.3 Arrays auxiliares

| Global | Uso inferido |
|---|---|
| `DAT_004491cc` | Flags de disponibilidade/atividade por slot, indexadas por slot. |
| `DAT_004491cd` | Flags usadas no fallback aleatório de `AttemptSecondaryAIAction`. |
| `DAT_00448238` | Buffer de candidatos de ação; cada candidato ocupa 5 bytes. |
| `DAT_0044405c` | Tabela de bytes usada em `UnknownHelper00402b70`. |
| `DAT_0044406c` | Tabela de bytes usada em `UnknownHelper00402b70`. |
| `DAT_004495ac` | Estado/objeto de RNG. |

### 2.4 Controlador de IA (`this`)

Em `ValidateOrApplyAction` e `ExecuteAIAction`, `this` é tratado como array de `int` indexado por slot:

```c
*(int *)((char *)this + slot * 4) = 5;
```

Inferência: é um controlador de IA ou array de cooldowns/timers por slot.

---

## 3. Lógica de jogo

### 3.1 `AttemptSecondaryAIAction` — ação secundária

Entrada: `param_1` = slot de origem.

Comportamento observado:

1. Obtém o array de entidades.
2. Procura, entre os slots `1..12`, uma entidade:
   - diferente do slot de origem;
   - com flag de disponibilidade ativa em `DAT_004491cc`;
   - com distância em X de no máximo 6;
   - com distância em Y de no máximo 6.
3. Se encontrar uma entidade próxima, retorna `0`.  
   Inferência: a ação secundária não é tentada quando há entidade próxima.
4. Se não encontrar, entra em fallback:
   - sorteia `uVar4 = rand(rng, 12)`;
   - procura um slot disponível em `DAT_004491cd`, diferente do slot de origem;
   - se não encontrar em até 12 tentativas, retorna `0`;
   - monta ação:
     - byte 0: `0x2a`;
     - bytes 1..2: alvo sorteado (`local_7`);
   - envia ação com `FUN_004238a0(state, param_1, &local_8, 3)`;
   - define `*(uint *)(base + slot * 4) = rand(rng, 5) + 5`;
   - retorna `1`.

Observação importante: no decompilado, `local_4` é usado como base de escrita sem inicialização visível. Isso pode ser artefato do decompilador ou variável otimizada. Na reimplementação, esse ponto deve ser validado contra o binário original (inferência).

### 3.2 `ReturnZero`

Função trivial. Provável placeholder, callback padrão ou stub de interface (inferência).

### 3.3 `ValidateOrApplyAction` — escolha de categoria

Entrada:

- `this`: controlador/array de timers por slot.
- `param_1`: slot.
- `param_2`: ponteiro para descritor de ação; o byte em `param_2 + 1` é uma máscara de categorias desabilitadas.

Lógica:

1. Obtém a entidade do slot.
2. Lê `mask = *(byte *)(param_2 + 1)`.
3. Inicializa:
   - `bestIndex = -1`;
   - `bestValue = 1000000` (`0xf4241`).
4. Para cada categoria, se o bit correspondente não estiver na máscara e o campo da entidade for menor que o melhor valor atual, atualiza `bestIndex` e `bestValue`:
   - bit `0x01` desabilita categoria `0`, campo `+0x20c`;
   - bit `0x02` desabilita categoria `1`, campo `+0x208`;
   - bit `0x04` desabilita categoria `2`, campo `+0x1fc`;
   - bit `0x08` desabilita categoria `3`, campo `+0x200`;
   - bit `0x10` desabilita categoria `4`, campo `+0x204`.
5. Se a categoria `4` for a melhor, chama `ExecuteAIAction(this, slot, 4)` e retorna `0`.
6. Se alguma categoria `0..3` for a melhor, chama `ExecuteAIAction(this, slot, bestIndex)` e retorna `0`.
7. Se nenhuma categoria for selecionada, retorna `1`.

Inferência: os campos `+0x1fc`, `+0x200`, `+0x204`, `+0x208`, `+0x20c` representam custos, prioridades ou timers; valores menores indicam maior urgência.

### 3.4 `ExecuteAIAction` — execução por categoria

Entrada:

- `this`: controlador/array de timers por slot.
- `param_1`: slot.
- `param_2`: categoria (`0..4`).

Comportamento:

1. Obtém a entidade do slot.
2. Inicializa `candidateCount = 0` em `local_4`.
3. Conforme a categoria, chama helpers que preenchem `DAT_00448238` com candidatos de 5 bytes.
4. Se `candidateCount > 0`, sorteia um candidato e envia a ação.
5. Ao final, define `*(int *)(this + slot * 4) = 5`.

Categorias observadas:

| Categoria | Helpers chamados | Observação |
|---:|---|---|
| `0` | `00402ab0`, `00402b10`, `00402b70`, `00402c00`, `00402c90`, `FUN_00403160` | Se não houver candidatos, cai para categoria `1`. |
| `1` | `00402cf0`, `00402dc0`, `00402c00`, `FUN_00403160` | Se não houver candidatos, cai para categoria `2`. |
| `2` | `00402e20`, `FUN_00402f20`, `00402dc0` | Depois verifica candidatos. |
| `3` | `FUN_00403030`, `FUN_004030a0` | Se não houver candidatos, cai para categoria `4`. |
| `4` | `00402c90`, `00402ab0`, `FUN_00403100`, `FUN_00403160` | Depois verifica candidatos. |

Envio da ação sorteada:

- `index = rand(rng, candidateCount)`;
- `entry = &DAT_00448238 + index * 5`;
- se `entry[0] == '"'` (`0x22`), envia 5 bytes diretamente;
- caso contrário, constrói um descritor de 3 bytes:
  - byte 0 = `entry[0]`;
  - bytes 1..2 = `entry[3..4]` (little-endian, inferência);
  - envia 3 bytes.

Inferência: entradas de 5 bytes podem conter dados extras; entradas de 3 bytes são ações simples.

### 3.5 Helpers de candidatos

Todos os helpers seguem um padrão:

1. Chamam `FUN_004202a0(entity, alvoOuParametro, &flags)`.
2. Exigem retorno diferente de zero.
3. Exigem que `flags` tenha os bits `0x100`, `0x200`, `0x400`, `0x800` e `0x1000` ativos.
4. Se aprovado, escrevem um candidato em `buffer[count * 5]` e incrementam `count`.

Bits exigidos (inferência): condições de capacidade/estado da entidade, como poder agir, ter recurso, estar viva, etc. Os nomes exatos não podem ser determinados sem mais contexto.

Tabela de candidatos:

| Helper | Código de ação | Alvo/parâmetro | Dados extras |
|---|---:|---|---|
| `00402ab0` | `0x1b` | `0x32` | nenhum |
| `00402b10` | `0x1d` | `0x30` | nenhum |
| `00402b70` | `0x22` | `0x36` | bytes `+1`, `+2` sorteados a partir de `DAT_0044405c` e `DAT_0044406c` |
| `00402c00` | `0x25` | slot com sprite `0x37` | apenas o primeiro slot válido |
| `00402c90` | `0x19` | `0x3a` | nenhum |
| `00402cf0` | `0x27` se sprite for `0x21`; `0x28` se sprite for `0x22` ou `0x23` | slot com sprite `0x21`/`0x22`/`0x23` | apenas o primeiro slot válido; exige `entity[+0x1fc] <= 800000` |
| `00402dc0` | `0x24` | `0x31` | nenhum |
| `00402e20` | `0x27` (inferência) | slot com sprite em conjunto `{0x21, 0x14, 0x24, 0x25, 0x26, 0x3d, 0x3e, 0x28, 0x29}` | trecho final truncado no material fornecido; provável escrita padrão de candidato |

`UnknownHelper00402c00` varre slots de `1` até `state->count - 1` e só considera entidades cujo campo `+0x08` seja `0x37`. `UnknownHelper00402cf0` faz varredura semelhante para sprites `0x21`, `0x22` e `0x23`.

`UnknownHelper00402e20` só executa se `entity[+0x1fc] < 0x61a81` (`400001` decimal). A parte final do decompilado está truncada, mas a estrutura visível indica varredura de slots e teste dos mesmos bits de `FUN_004202a0`.

---

## 4. Fluxo completo resumido

```text
ValidateOrApplyAction(slot, actionDescriptor)
  -> lê máscara em actionDescriptor[1]
  -> escolhe categoria de menor valor entre campos habilitados
  -> se encontrou:
       ExecuteAIAction(slot, categoria)
         -> monta candidatos conforme categoria
         -> se houver candidatos:
              sorteia um
              envia ação via FUN_004238a0
         -> this[slot] = 5
  -> retorna 0
  -> se não encontrou:
       retorna 1
```

```text
AttemptSecondaryAIAction(slot)
  -> se existe entidade próxima disponível:
       retorna 0
  -> senão:
       sorteia alvo disponível
       envia ação 0x2a para slot
       thisOuArray[slot] = rand(5)+5
       retorna 1
```

---

## 5. Como reimplementar em `src/`

### 5.1 Estratégia recomendada

Não reimplementar como código C bruto com offsets mágicos. Criar uma camada de compatibilidade que preserve comportamento, mas use estruturas tipadas. Manter os valores hexadecimais como constantes nomeadas para facilitar auditoria.

Sugestão de módulos:

```text
src/
  bbb2002/
    game_state.h
    entity.h
    ai_controller.h
    ai_actions.h
    ai_actions.cpp
    secondary_ai.cpp
    rng.h
    action_queue.h
```

### 5.2 Estruturas tipadas

```cpp
struct Entity {
    // offsets conhecidos
    std::int16_t spriteType;      // +0x08
    std::int16_t x;               // +0x54 (inferência)
    std::int16_t y;               // +0x56 (inferência)
    std::int32_t metric1;         // +0x1fc
    std::int32_t metric2;          // +0x200
    std::int32_t metric3;          // +0x204
    std::int32_t metric4;          // +0x208
    std::int32_t metric5;          // +0x20c
};

struct GameState {
    std::int32_t slotCount;       // +0x38
    Entity** entities;            // +0x40
};

struct AiController {
    std::vector<std::int32_t> slotTimers; // equivalente a this[slot]
};
```

### 5.3 Constantes

```cpp
constexpr std::uint8_t ACTION_19 = 0x19;
constexpr std::uint8_t ACTION_1B = 0x1b;
constexpr std::uint8_t ACTION_1D = 0x1d;
constexpr std::uint8_t ACTION_22 = 0x22;
constexpr std::uint8_t ACTION_24 = 0x24;
constexpr std::uint8_t ACTION_25 = 0x25;
constexpr std::uint8_t ACTION_27 = 0x27;
constexpr std::uint8_t ACTION_28 = 0x28;
constexpr std::uint8_t ACTION_2A = 0x2a;

constexpr std::uint16_t TARGET_30 = 0x30;
constexpr std::uint16_t TARGET_31 = 0x31;
constexpr std::uint16_t TARGET_32 = 0x32;
constexpr std::uint16_t TARGET_36 = 0x36;
constexpr std::uint16_t TARGET_3A = 0x3a;

constexpr std::uint32_t MAX_DISTANCE = 6;
constexpr std::int32_t DEFAULT_TIMER = 5;
```

### 5.4 Interface de RNG e disponibilidade

```cpp
class Rng {
public:
    virtual ~Rng() = default;
    virtual std::uint32_t next(std::uint32_t exclusiveMax) = 0;
};

class Availability {
public:
    virtual ~Availability() = default;
    virtual bool isPrimaryAvailable(std::uint32_t slot) const = 0;
    virtual bool isSecondaryAvailable(std::uint32_t slot) const = 0;
};
```

### 5.5 `AttemptSecondaryAIAction`

```cpp
std::uint32_t AttemptSecondaryAIAction(
    GameState& state,
    AiController& controller,
    Availability& availability,
    Rng& rng,
    std::uint16_t originSlot)
{
    Entity* origin = state.entities[originSlot];

    // Procura entidade próxima.
    for (std::uint32_t slot = 1; slot <= 12; ++slot) {
        if (slot == originSlot) continue;
        if (!availability.isPrimaryAvailable(slot)) continue;

        Entity* other = state.entities[slot];
        if (!other) continue;

        int dx = origin->x - other->x;
        int dy = origin->y - other->y;
        if (std::abs(dx) <= 6 && std::abs(dy) <= 6) {
            return 0; // há entidade próxima: não tenta ação secundária
        }
    }

    // Fallback aleatório.
    std::uint32_t randomBase = rng.next(12);
    for (std::uint32_t attempt = 1; attempt <= 12; ++attempt) {
        std::uint32_t idx = (randomBase + attempt) % 12;
        std::uint32_t candidateSlot = idx + 1;

        if (candidateSlot == originSlot) continue;
        if (!availability.isSecondaryAvailable(idx)) continue;

        // Monta ação de 3 bytes: [0x2a, 0x00, candidateSlot?]
        // O layout exato do alvo deve ser validado; aqui preserva-se
        // a intenção observada: tipo 0x2a + alvo candidateSlot.
        ActionDescriptor action{};
        action.bytes[0] = ACTION_2A;
        action.bytes[1] = 0;
        action.bytes[2] = static_cast<std::uint8_t>(candidateSlot);

        EnqueueAction(state, originSlot, action, 3);

        controller.slotTimers[originSlot] = rng.next(5) + 5;
        return 1;
    }

    return 0;
}
```

Nota: o layout exato de `local_7` e a base de `local_4` devem ser confirmados. A reimplementação acima preserva a intenção, mas não deve ser considerada byte-a-byte final sem validação (inferência).

### 5.6 `ValidateOrApplyAction`

```cpp
std::uint32_t ValidateOrApplyAction(
    AiController& controller,
    GameState& state,
    std::uint16_t slot,
    const ActionDescriptor& descriptor)
{
    Entity* entity = state.entities[slot];
    std::uint8_t mask = descriptor.bytes[1];

    int bestIndex = -1;
    std::int32_t bestValue = 1000000;

    auto consider = [&](int bit, int category, std::int32_t value) {
        if ((mask & bit) == 0 && value < bestValue) {
            bestIndex = category;
            bestValue = value;
        }
    };

    consider(0x01, 0, entity->metric5); // +0x20c
    consider(0x02, 1, entity->metric4); // +0x208
    consider(0x04, 2, entity->metric1); // +0x1fc
    consider(0x08, 3, entity->metric2); // +0x200
    consider(0x10, 4, entity->metric3); // +0x204

    if (bestIndex == 4) {
        ExecuteAIAction(controller, state, slot, 4);
        return 0;
    }
    if (bestIndex != -1) {
        ExecuteAIAction(controller, state, slot, bestIndex);
        return 0;
    }
    return 1;
}
```

### 5.7 `ExecuteAIAction`

```cpp
void ExecuteAIAction(
    AiController& controller,
    GameState& state,
    std::uint16_t slot,
    std::uint32_t category)
{
    Entity* entity = state.entities[slot];
    CandidateBuffer buffer{};
    std::int32_t count = 0;

    switch (category) {
        case 0:
            Helper00402ab0(entity, &count, buffer);
            Helper00402b10(entity, &count, buffer);
            Helper00402b70(entity, &count, buffer);
            Helper00402c00(state, entity, &count, buffer);
            Helper00402c90(entity, &count, buffer);
            Unknown00403160(entity, &count, buffer);
            if (count < 1) { category = 1; /* fallthrough controlado */ }
            break;
        case 1:
            Helper00402cf0(state, entity, &count, buffer);
            Helper00402dc0(entity, &count, buffer);
            Helper00402c00(state, entity, &count, buffer);
            Unknown00403160(entity, &count, buffer);
            if (count < 1) { category = 2; }
            break;
        case 2:
            Helper00402e20(state, entity, &count, buffer);
            Unknown00402f20(entity, &count, buffer);
            Helper00402dc0(entity, &count, buffer);
            break;
        case 3:
            Unknown00403030(entity, &count, buffer);
            Unknown004030a0(entity, &count, buffer);
            if (count <= 0) { category = 4; }
            break;
        case 4:
            Helper00402c90(entity, &count, buffer);
            Helper00402ab0(entity, &count, buffer);
            Unknown00403100(entity, &count, buffer);
            Unknown00403160(entity, &count,