# Relatório de Design: Minijogos de Perfil (BBB 2002)

## 1. Contexto e Análise de Lacuna

O código fornecido (`simulation.c`) implementa a máquina de estados principal do jogo. A tela `SIM_PROFILE` (ativada via `notice(SIM_PROFILE, 81)` em `simulation_dismiss`) permite ao jogador escolher uma "bola" (0-11) que mapeia diretamente para `sim.trait[player]` e `sim.ball[player]` (linha 273-275).

**Evidência de Strings Não Utilizadas:**
*   **Tipos de Perfil (IDs 82-88):** `menu_get_string(82)` a `menu_get_string(88)` (7 strings). No código, `message(90+ball)` usa IDs 90-101 (12 strings) para feedback da escolha da bola.
*   **Critérios (IDs 200-219):** `menu_get_string(200)` a `menu_get_string(219)` (20 strings). Não há nenhuma referência a esses IDs no código C fornecido.

**Conclusão:** Existe um sistema de "Perfil" mais rico definido nas strings (7 Tipos × ~3 Critérios c/ pesos) que não foi implementado na lógica C. O sistema atual é uma escolha única e binária (Escolhe Bola -> Define Trait/Ball).

---

## 2. Proposta de Design: "Dinâmica de Perfil em Etapas"

### 2.1. Conceito Central (Inferência)
Transformar a tela `SIM_PROFILE` em um fluxo de 3 etapas sequenciais usando **apenas** os dados existentes:
1.  **Escolha do Arquetipo (Tipo 82-88):** Define a personalidade base (ex: "Líder", "Observador", "Explosivo").
2.  **Calibração de Atributos (Critérios 200-219):** Apresenta 3 critérios relevantes para o tipo escolhido; o jogador distribui pontos (0-100%).
3.  **Confirmação e Geração da Bola:** Calcula a `ball` (0-11) e `trait` resultantes com base nos pesos, mantendo compatibilidade com `assign_balls()` e `simulation_profile()`.

### 2.2. Mapeamento de Dados (Inferência de Estrutura)

Como não há arrays C para pesos, **definimos a tabela de mapeamento estática abaixo como parte do design (Data-Driven)**, derivável das strings se existissem metadados, mas aqui proposta como *faithful reconstruction*.

| Tipo (Str ID) | Nome (Hipótese) | Critérios (Str IDs) | Pesos p/ Bola (0-11) | Atributos Base Afetados |
| :--- | :--- | :--- | :--- | :--- |
| **82** | **Líder Nato** | 200 (Carisma), 201 (Decisão), 202 (Estratégia) | Bola 0, 1, 4 | `ATTR_CHARISMA`, `ATTR_CHARACTER` |
| **83** | **Estrategista** | 203 (Observação), 204 (Frieza), 205 (Planejamento) | Bola 2, 5, 8 | `ATTR_INTELLIGENCE`, `ATTR_CHARACTER` |
| **84** | **Social/Comunicativo** | 206 (Empatia), 207 (Humor), 208 (Popularidade) | Bola 3, 6, 9 | `ATTR_HUMOR`, `ATTR_CHARISMA` |
| **85** | **Competitivo/Atleta** | 209 (Força), 210 (Resistência), 211 (Vontade) | Bola 1, 4, 7 | `ATTR_STRENGTH`, `ATTR_CHARACTER` |
| **86** | **Observador/Quieto** | 212 (Discrição), 213 (Análise), 214 (Paciência) | Bola 2, 8, 11 | `ATTR_INTELLIGENCE`, `ATTR_STRENGTH` |
| **87** | **Explosivo/Emocional** | 215 (Impulsividade), 216 (Drama), 217 (Intensidade) | Bola 5, 7, 10 | `ATTR_HUMOR`, `ATTR_CHARISMA` (Negativo p/ Affinity) |
| **88** | **Neutro/Adaptável** | 218 (Equilíbrio), 219 (Versatilidade), 200 (Carisma) | Bola 0, 3, 6, 9, 11 | Todos (Baixo peso) |

> **Nota:** As Bolas 0-11 correspondem aos índices usados em `assign_balls()` e `menu_get_string(102+ball)`. O mapeamento acima garante que cada Tipo tenha 3-4 "Bolas Ideais".

---

## 3. Fluxo de Implementação (State Machine Extension)

Estendemos `sim.stage` dentro de `SIM_PROFILE`:
*   `stage 0`: **Seleção de Tipo** (Mostra strings 82-88).
*   `stage 1`: **Calibração de Critérios** (Mostra 3 strings de 200-219 p/ tipo; Input: % por critério).
*   `stage 2`: **Resumo & Confirmação** (Calcula `ball`/`trait` final; Mostra string 90+ball).
*   `stage 3`: **Finalizado** (Permite `simulation_dismiss` avançar para `SIM_HOUSE`).

### 3.1. Estruturas de Dados Adicionadas (em `simulation.c` static context)

```c
// Adicionar ao struct sim static
struct {
    int profile_step;      // 0=Tipo, 1=Critérios, 2=Confirma
    int chosen_type;       // 0-6 (map 82-88)
    int criteria_vals[3];  // 0-100 cada
    int criteria_ids[3];   // String IDs 200-219 ativos
    int calculated_ball;   // Resultado do cálculo
} profile_ui;
```

### 3.2. Lógica de Cálculo da Bola (Determinístico)

```c
// Tabela estática de pesos: [Tipo 0-6][Bola 0-11] = Peso (0-100)
// Baseado na Tabela 2.2. Valores de exemplo:
static const uint8_t TYPE_BALL_WEIGHTS[7][12] = {
    {80, 60, 10, 10, 40,  0,  0,  0,  0,  0,  0,  0}, // 82 Líder
    { 0,  0, 70,  0,  0, 60,  0,  0, 50,  0,  0,  0}, // 83 Estrategista
    { 0,  0,  0, 80,  0,  0, 70,  0,  0, 60,  0,  0}, // 84 Social
    { 0, 50,  0,  0, 70,  0,  0, 60,  0,  0,  0,  0}, // 85 Atleta
    { 0,  0, 60,  0,  0,  0,  0,  0, 70,  0,  0, 50}, // 86 Observador
    { 0,  0,  0,  0,  0, 80,  0, 70,  0,  0, 60,  0}, // 87 Explosivo
    {40,  0,  0, 40,  0,  0, 40,  0,  0, 40,  0, 40}  // 88 Neutro
};

static void profile_calculate_ball(void) {
    int type = sim.profile_ui.chosen_type;
    int *vals = sim.profile_ui.criteria_vals; // 0-100
    int best_ball = 0, best_score = -1;

    for (int b = 0; b < 12; b++) {
        int base_w = TYPE_BALL_WEIGHTS[type][b];
        if (base_w == 0) continue; // Bola não compatível com tipo
        
        // Score = Peso Base * Média dos Critérios (Normalizado)
        // Inferência: Critérios modulam a aptidão para a bola.
        int mod = (vals[0] + vals[1] + vals[2]) / 3; 
        int score = (base_w * mod) / 100;
        
        // Tie-break: Bola do jogador (sim.ball[player]) tem prioridade se empate
        if (score > best_score || (score == best_score && b == sim.ball[sim.player])) {
            best_score = score; best_ball = b;
        }
    }
    sim.profile_ui.calculated_ball = best_ball;
}
```

---

## 4. API de Input Proposta (Compatível com `simulation_choose`/`simulation_profile`)

Mantemos assinaturas existentes, interpretando `id`/`ball` conforme `stage`.

### 4.1. `bool simulation_choose(int id)` -> Usado para **Etapa 0 (Tipo)**
*   **Contexto:** `sim.screen == SIM_PROFILE && sim.stage == 0`
*   **Input `id`:** 0 a 6 (Índice do Tipo: 82+id).
*   **Ação:**
    1.  Valida `id`.
    2.  `sim.profile_ui.chosen_type = id`.
    3.  Carrega `criteria_ids` da Tabela 2.2 para `sim.profile_ui.criteria_ids`.
    4.  Zera `criteria_vals`.
    5.  `sim.stage = 1`.
    6.  `message(82 + id)` (Feedback: "Você escolheu: [Tipo]").
    7.  Retorna `true`.

### 4.2. `bool simulation_profile(int criterion_idx, int value)` -> **NOVA ASSINATURA/SEMÂNTICA para Etapa 1**
*   *Nota: Para não quebrar API legada, sugerimos overload via `sim.stage` ou nova função `simulation_profile_criteria`. Abaixo assumimos extensão de `simulation_profile` onde `ball` vira `criterion_idx` se `stage==1`.* 
*   **Contexto:** `sim.screen == SIM_PROFILE && sim.stage == 1`
*   **Input:** `criterion_idx` (0, 1, 2), `value` (0-100).
*   **Ação:**
    1.  Valida índice e valor.
    2.  `sim.profile_ui.criteria_vals[criterion_idx] = value`.
    3.  Se todos 3 preenchidos (`>0` ou flag `set`):
        *   Chama `profile_calculate_ball()`.
        *   `sim.stage = 2`.
        *   `message(90 + sim.profile_ui.calculated_ball)` (Mostra string da Bola resultante).
    4.  Retorna `true`.

### 4.3. `bool simulation_confirm_profile(void)` -> **Etapa 2 (Confirmação)**
*   **Contexto:** `sim.screen == SIM_PROFILE && sim.stage == 2`
*   **Ação:**
    1.  `sim.ball[sim.player] = sim.profile_ui.calculated_ball`.
    2.  `sim.trait[sim.player] = sim.profile_ui.chosen_type` (Armazena Tipo 0-6 no trait).
    3.  Aplica bônus base nos `sim.needs[player]` conforme Tabela 2.2 (ex: Líder +10 Acceptance).
    4.  `sim.stage = 3`.
    5.  `message(81)` ("Perfil Confirmado. Bem-vindo à casa.").
    6.  Retorna `true`.

### 4.4. `simulation_dismiss()` Atualizado (Case `SIM_PROFILE`)
```c
case SIM_PROFILE:
    if (sim.stage == 0) { /* Não permite pular */ return; }
    if (sim.stage == 1) { /* Auto-preenche faltantes com 50 e avança */ 
        for(int i=0;i<3;i++) if(sim.profile_ui.criteria_vals[i]==0) sim.profile_ui.criteria_vals[i]=50;
        profile_calculate_ball(); sim.stage=2; message(90+sim.profile_ui.calculated_ball); return;
    }
    if (sim.stage == 2) { simulation_confirm_profile(); return; }
    if (sim.stage == 3) { 
        assign_balls(); 
        sim.screen = SIM_HOUSE; 
        house_view_follow(); 
        report("Voce entrou na casa: %s", game_get_state()->participants[sim.player].name); 
    }
    break;
```

---

## 5. Integração com Sistemas Existentes

### 5.1. `assign_balls()` (Linha 48-58)
*   **Inalterado.** O jogador mantém sua `sim.ball[player]` calculada. NPCs embaralham as restantes. **Compatibilidade 100%.**

### 5.2. `simulation_auto()` (Linha 330-336)
*   **Atualização necessária:** Se `screen==SIM_PROFILE && stage==0`: Escolhe Tipo aleatório (0-6).
*   Se `stage==1`: Preenche critérios com `40 + rand()%40` (40-80) e avança.
*   Se `stage==2`: Chama `simulation_confirm_profile()`.

### 5.3. `needs_init` / Atributos (Linha 165-170)
*   **Pós-Confirmação:** Aplicar modificadores no `sim.needs[player].acceptance` e `fun` baseados no `chosen_type`.
    *   Ex: Tipo 82 (Líder) -> `acceptance += 15`.
    *   Ex: Tipo 87 (Explosivo) -> `acceptance -= 10`, `fun += 10`.

### 5.4. `relations_init` (Linha 171)
*   **Inferência:** `sim.trait[player]` agora guarda o **Tipo (0-6)**, não a Bola.
*   Lógica de `least_liked` / `conspiracy` pode ler `sim.trait[i]` para modular afinidade inicial (ex: Líderes se dão mal com Explosivos).

---

## 6. Plano de Testes (Caixa Branca / Caixa Preta)

### 6.1. Testes Unitários (C)

```c
// Teste 1: Fluxo Completo Tipo "Líder" (82) -> Bola 0
void test_profile_leader_flow() {
    simulation_init(12345);
    // Força player 0
    sim.player = 0; sim.screen = SIM_PROFILE; sim.stage = 0;
    
    // Etapa 0: Escolhe Tipo 0 (Líder)
    assert(simulation_choose(0) == true);
    assert(sim.stage == 1);
    assert(sim.profile_ui.chosen_type == 0);
    assert(sim.profile_ui.criteria_ids[0] == 200); // Carisma
    
    // Etapa 1: Define Critérios Altos
    simulation_profile(0, 90); // Carisma
    simulation_profile(1, 80); // Decisão
    simulation_profile(2, 70); // Estratégia
    assert(sim.stage == 2);
    // Com pesos 80,60,40 e média 80 -> Bola 0 (80*0.8=64) vence Bola 1 (60*0.8=48)
    assert(sim.profile_ui.calculated_ball == 0); 
    assert(strcmp(simulation_message(), menu_get_string(90)) == 0); // String Bola 0
    
    // Etapa 2: Confirma
    assert(simulation_confirm_profile() == true);
    assert(sim.ball[0] == 0);
    assert(sim.trait[0] == 0); // Tipo Líder
    assert(sim.stage == 3);
    
    // Dismiss -> Casa
    simulation_dismiss();
    assert(sim.screen == SIM_HOUSE);
    assert(sim.ball[0] == 0); // Mantido
}

// Teste 2: Auto-Play (NPC/Simulação Rápida)
void test_profile_auto() {
    simulation_init(999);
    sim.screen = SIM_PROFILE; sim.stage = 0; sim.player = 1;
    simulation_auto(); // Etapa 0
    assert(sim.stage == 1);
    simulation_auto(); // Etapa 1 (Preenche todos)
    assert(sim.stage == 2);
    simulation_auto(); // Etapa 2
    assert(sim.stage == 3);
    simulation_auto(); // Dismiss
    assert(sim.screen == SIM_HOUSE);
}

// Teste 3: Compatibilidade assign_balls
void test_ball_assignment_uniqueness() {
    simulation_init(42);
    // Simula 12 perfis distintos via auto
    for(int p=0; p<12; p++) {
        sim.player = p; sim.screen = SIM_PROFILE; sim.stage = 0;
        simulation_auto(); simulation_auto(); simulation_auto(); simulation_auto();
    }
    // Verifica se assign_balls (chamado no dismiss final do player real) 
    // não duplica bolas. Requer simulação completa ou mock.
    // Aqui apenas verifica se bolas iniciais (traits) são 0-6 (tipos)
    for(int i=0;i<12;i++) assert(sim.trait[i] >= 0 && sim.trait[i] <= 6);
}
```

### 6.2. Testes de Integração (Gameplay)

| Cenário | Entrada | Resultado Esperado (Strings/Logs) |
| :--- | :--- | :--- |
| **Jogador "Social" (84)** | Tipo 2 (idx), Critérios (90, 90, 90) | Bola 3 ou 6 selecionada. `acceptance` alta. `relations` iniciais positivas com maioria. |
| **Jogador "Explosivo" (87)** | Tipo 5 (idx), Critérios (100, 100, 100) | Bola 5, 7 ou 10. `acceptance` baixa. `report` log mostra "Voto do Grupo: X -> Player" frequente. |
| **Pular Calibração (Dismiss cedo)** | `simulation_dismiss()` no Stage 1 | Critérios default 50. Bola calculada pela média. Não trava. |
| **Save/Load** | `simulation_save` -> `load` no Stage 2 | `profile_ui` restaurado. `sim.stage` == 2. Mensagem correta (90+ball). |

---

## 7. Rastreabilidade de Strings (Inventário)

| Faixa ID | Uso Atual | Uso Proposto | Status |
| :--- | :--- | :--- | :--- |
| **3** | `SIM_SELECT` ("Escolha participante") | Mantido | ✅ |
| **34** | `SIM_PROVA` ("Prova do Líder") | Mantido | ✅ |
| **41/42** | `SIM_NOMINATION` (Indicação) | Mantido | ✅ |
| **51/52** | `SIM_GROUP` (Votação Casa) | Mantido | ✅ |
| **61/63/64** | `PAREDAO`/`RESULT`/`WINNER` | Mantido | ✅ |
| **81** | `SIM_PROFILE` Inicial ("Defina seu perfil") | **Tela Final (Stage 3)** | 🔄 Movido |
| **82-88** | **NÃO USADO** | **Stage 0: Opções de Tipo (7)** | ✨ **Novo** |
| **90-101** | `simulation_profile` feedback (12 Bolas) | **Stage 2: Resultado Cálculo Bola** | 🔄 Mantido |
| **102-113** | `open_envelope` (Nome Bolas p/ Líder) | Mantido (Nomes das Bolas) | ✅ |
| **200-219** | **NÃO USADO** | **Stage 1: Nomes dos Critérios (3 por Tipo)** | ✨ **Novo** |
| **220-223** | `GAMEOVER`/Outros | Mantido | ✅ |

---

## 8. Resumo de Alterações no Código (Diff Conceitual)

1.  **Struct `sim`**: Adicionar `ProfileUI profile_ui;`.
2.  **`simulation_init`**: Zerar `profile_ui`.
3.  **`simulation_choose`**: Adicionar bloco `if (screen==SIM_PROFILE && stage==0)`.
4.  **`simulation_profile`**: Mudar assinatura/comportamento para `if (screen==SIM_PROFILE && stage==1) { criteria_idx=ball; value=?? }`. *Requer decisão de API: novo parâmetro ou struct input.* Sugestão: `bool simulation_profile_criteria(int idx, int val)`.
5.  **`simulation_confirm_profile`**: Nova função interna (ou `simulation_dismiss` trata stage 2).
6.  **`simulation_dismiss`**: Expandir `case SIM_PROFILE` para máquina de 4 estágios.
7.  **`simulation_auto`**: Implementar lógica automática para 3 estágios.
8.  **`simulation_save/load`**: Serializar `profile_ui`.
9.  **Tabela Estática `TYPE_BALL_WEIGHTS[7][12]`**: Adicionar no topo do `.c`.

---

## 9. Conformidade e Riscos

*   **Fidelidade:** Usa **exclusivamente** strings 82-88 e 200-219 como conteúdo textual. Lógica de "Bolas" (0-11) preservada para compatibilidade com `assign_balls`, `open_envelope`, `publicvote`.
*   **Implementabilidade:** Zero dependências externas. Apenas arrays estáticos e expansão de `sim.stage`.
*   **Risco (Inferência):** Mapeamento Tipo->Critérios->Bolas (Tabela 2.2) é **reconstruído**. Se strings originais tiverem semântica diferente, pesos precisam ajuste. Sugere-se `printf` debug no `profile_calculate_ball` para validar distribuição de bolas nos testes.
*   **Savegame:** `simulation_load` tem fallback (`magic` check). Nova struct `profile_ui` dentro de `sim` é salva no blob `fwrite(&sim...)`. **Compatível** desde que `sizeof(sim)` não mude em builds antigas (adicione no final da struct).