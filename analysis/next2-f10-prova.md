# Relatório de Análise: Prova do Líder (Frente 10 - BBB 2002)

## 1. Estado Atual do Código (`paredao_screen.c`)

### 1.1 Telas e Fluxo (`SimulationScreen`)
O arquivo implementa a renderização e input para os estados de simulação via `simulation_screen()`:
- **SIM_SELECT**: Seleção de participante (início de jogo/perfil).
- **SIM_PROFILE**: Exibição de atributos (`roster_get`, `profile_render`).
- **SIM_PROVA**: **Foco deste relatório**. Três estágios (`simulation_stage()`):
  - **Stage 0**: Tela inicial "Iniciar Prova" (string 31), botão "Continuar" (string 70), arte estática `artwork_region(15, ...)`.
  - **Stage 1**: Mesma arte, clique na região (230,165)-(410,273) chama `simulation_dismiss()`. Sem botão visível.
  - **Stage >=2**: Tela de resultado. Retrato do líder (`simulation_leader()`), nome, string 199 ("Venceu a Prova do Líder"), **nome da variante** via `menu_get_string(102 + simulation_ball(id))`, botão "Continuar" (70).
- **SIM_NOMINATION / SIM_GROUP**: Indicação do líder / Votação da casa.
- **SIM_PAREDAO / SIM_RESULT / SIM_WINNER / SIM_GAMEOVER**: Resolução do paredão.

### 1.2 Estruturas e Funções Críticas (Externas)
- `simulation_ball(int participant_id)`: Retorna índice da variante da prova (usado em string 102+).
- `simulation_profile_game()`, `simulation_profile_secret()`: Parâmetros para `profile_render` (stage 1 em `SIM_PROFILE`).
- `simulation_message()`: Texto dinâmico por estágio.
- `simulation_choose(int idx)`, `simulation_dismiss()`, `simulation_init(int year)`: Controle de fluxo.
- `profile_render(int game, int stage, int chosen, int secret)`: Renderiza minijogo/perfil (usado em `SIM_PROFILE` stage 1).
- `artwork_region(int id, sx, sy, sw, sh, dx, dy, dw, dh)`: Desenha região da arte da prova (ID 15).

### 1.3 Assets Conhecidos (Strings/Arte)
- **Strings**: 31 (Iniciar), 70 (Continuar), 199 (Venceu), 102+ (Nomes das variantes, índice = `simulation_ball`).
- **Arte**: Imagem 2 (background), Região 15 (ilustração da prova), Retratos (0-11).

---

## 2. Lacunas Concretas para Fidelidade (Prova do Líder)

| Lacuna | Descrição | Origem Necessária | Status |
| :--- | :--- | :--- | :--- |
| **Motor de Minijogo Ausente** | `simulation_dismiss()` no Stage 1 transiciona para onde? Não há estado `SIM_MINIGAME` ou loop de gameplay no código atual. | `simulation.c` / Novo `minigame.c` | Crítica |
| **Definição de Variantes** | `simulation_ball(id)` retorna índice, mas não há dado associado: tipo (resistência, quiz, habilidade), duração, dificuldade, assets específicos, lógica de vitória. | `DAT` original / `strings.txt` / `manual` | Crítica |
| **Participação do Jogador** | Nenhum input handling para gameplay (setas, espaço, mouse) durante a prova. Apenas clique para "dismiss". | `paredao_screen_key`/`click` (ausente para minigame) | Crítica |
| **Simulação de NPCs** | Lógica de como os 11 NPCs competem (atributos `roster_get->attributes` vs dificuldade). | `roster.c` + Regras originais | Crítica |
| **Cálculo de Resultado** | Como `simulation_leader()` é definido? Como `simulation_ball()` é sorteado/atribuído? | `simulation.c` | Crítica |
| **Tela de Instruções (Stage 1?)** | Stage 1 mostra arte mas sem texto explicativo da mecânica da variante atual. String 31 genérica ("Iniciar Prova"). | `menu_get_string` (específica por variante?) | Alta |
| **Perfil/Atributos na Prova** | `SIM_PROFILE` stage 1 chama `profile_render(simulation_profile_game(), ...)`. Relação entre atributos (Força, Inteligência, etc.) e performance na prova não implementada. | `profile.c`, `roster.c` | Alta |
| **Assets Específicos por Variante** | `artwork_region(15, ...)` fixo. Original provavelmente tem backgrounds/animações únicos por prova (ex: "Prova do Quarto Branco", "Prova da Resistência"). | `artwork.c` / `DAT` | Média |
| **Feedback Visual Durante Prova** | Barra de progresso, tempo restante, status dos oponentes, HUD. | `window.c`, `font.c` | Média |

> **(inferência)** `simulation_ball` provavelmente mapeia para um enum interno de provas (0..N) definido em `simulation.c` ou `defs.h`, cujos nomes vêm do bloco de strings 102+. O `DAT` original deve conter structs `ProvaDef { int string_id; int art_id; int type; int duration; int attr_weights[8]; }`.

---

## 3. Plano de Implementação (Itens Independentes, Um Dono/Arquivo)

### 3.1 `simulation.h` / `simulation.c` (Dono: Simulation Core)
- **SIM-01**: Adicionar `SIM_MINIGAME` em `SimulationScreen` enum.
- **SIM-02**: Implementar `simulation_start_prova(int leader_id, int ball_id)`: define líder, variante, inicializa estado do minijogo (timer, scores NPCs, estado jogador).
- **SIM-03**: Implementar `simulation_update_minigame(float dt)`: step da simulação (NPCs, física, quiz).
- **SIM-04**: Implementar `simulation_resolve_prova()`: determina vencedor, seta `simulation_leader()`, avança para `SIM_PROVA` stage 2.
- **SIM-05**: Expor `simulation_get_minigame_state()` -> struct `MinigameState*` para render/input.

### 3.2 `minigame.h` / `minigame.c` (Dono: Minigame Engine - **Novo Arquivo**)
- **MIN-01**: Definir `MinigameVariant` (struct de dados: `type`, `duration`, `art_id`, `instr_string_id`, `attr_weight[8]`, `difficulty`).
- **MIN-02**: Carregar tabela de variantes do `DAT` original (ou array estático se DAT não disponível) indexada por `ball_id` (0..N). Validar strings 102+.
- **MIN-03**: Implementar `minigame_init(const MinigameVariant* v, int player_id)`: aloca `MinigameState` (timer, scores[12], player_input_buffer, phase).
- **MIN-04**: Implementar `minigame_step(MinigameState* s, float dt, InputState* in)`: dispatch por `v->type` (ver MIN-05 a MIN-08).
- **MIN-05**: Tipo `RESISTENCIA`: Segurar tecla / clique periódico. Decaimento stamina baseado em `attr[FORCA]`/`attr[RESISTENCIA]`.
- **MIN-06**: Tipo `QUIZ`: Perguntas do `DAT` (string IDs). Tempo por pergunta. Acertos somam pontos. Peso `attr[INTELIGENCIA]`.
- **MIN-07**: Tipo `HABILIDADE` (Arcade): Move alvo, click timing. Peso `attr[AGILIDADE]`/`attr[REFLEXO]`.
- **MIN-08**: Tipo `SORTE` / `ESCOLHA`: `simulation_profile_secret()` / `profile_render` integração. RNG ponderado por `attr[SORTE]`.
- **MIN-09**: NPC AI: `minigame_npc_step(MinigameState* s, int npc_id, float dt)` usando atributos do `roster_get(npc_id)`.

### 3.3 `paredao_screen.c` (Dono: UI/Input Integration)
- **UI-01**: No `render`: case `SIM_MINIGAME`: chamar `minigame_render(simulation_get_minigame_state())`.
- **UI-02**: No `click`/`key`: case `SIM_MINIGAME`: converter input para `InputState`, passar para `minigame_step`.
- **UI-03**: Ajustar `SIM_PROVA` stage 1: exibir string de instrução da variante (`variant->instr_string_id`) em vez da string 31 genérica.
- **UI-04**: Garantir que clique na região (230,165)-(410,273) no stage 1 chame `simulation_start_prova(simulation_player(), simulation_ball(simulation_player()))` em vez de `dismiss`.

### 3.4 `profile.c` / `profile.h` (Dono: Profile/Selection Screen)
- **PRF-01**: `profile_render` stage 1 (`simulation_profile_game()==1`): Mostrar seleção de "estratégia" ou "atributo foco" se a prova permitir (ex: escolher resistência vs velocidade). Retornar escolha via `simulation_profile_secret()`.
- **PRF-02**: Validar se `simulation_profile_game()` retorna ID da prova atual para contextualizar UI.

### 3.5 `artwork.c` / `artwork.h` (Dono: Assets)
- **ART-01**: Mapear `variant->art_id` para `artwork_region` ou `artwork_animation` no minigame render.
- **ART-02**: Verificar se ID 15 é genérico ou específico. Carregar frames de animação se `DAT` indicar.

### 3.6 `roster.c` / `roster.h` (Dono: Data)
- **ROS-01**: Garantir `RosterEntry.attributes[8]` carrega do `DAT` original (Força, Agilidade, Inteligência, Resistência, Sorte, Carisma, Estratégia, Refleixo - **nomes inferidos do manual/DAT**).
- **ROS-02**: Função `roster_get_attribute(int id, int attr_idx)` para uso em `minigame_npc_step`.

---

## 4. Testes de Selftest Sugeridos (Asserts Nomeados)

```c
/* simulation_selftest.c */
void test_simulation_prova_flow(void) {
    simulation_init(2002);
    // 1. Chegar em SIM_PROVA stage 0
    ASSERT_EQ(simulation_screen(), SIM_PROVA);
    ASSERT_EQ(simulation_stage(), 0);
    ASSERT_STR_EQ(menu_get_string(31), "Iniciar Prova"); // String original

    // 2. Player clica "Iniciar" (stage 0 -> stage 1)
    paredao_screen_click(300, 440); // Botão 70
    ASSERT_EQ(simulation_stage(), 1);

    // 3. Player clica na área da prova (stage 1 -> MINIGAME)
    // Requer SIM-04 / UI-04 implementados
    paredao_screen_click(300, 200); // Região artwork
    ASSERT_EQ(simulation_screen(), SIM_MINIGAME); // NOVO ESTADO
    ASSERT_NOT_NULL(simulation_get_minigame_state());

    // 4. Verificar variante carregada
    MinigameState* ms = simulation_get_minigame_state();
    int ball = simulation_ball(simulation_player());
    ASSERT_EQ(ms->variant_id, ball);
    ASSERT_STR_EQ(menu_get_string(102 + ball), ms->variant->name_str); // Strings 102+

    // 5. Simular step até fim (mock time)
    for(int i=0; i<ms->variant->duration * 60; i++) minigame_step(ms, 1.0f/60.0f, NULL);
    ASSERT_TRUE(ms->finished);

    // 6. Resolução
    simulation_resolve_prova();
    ASSERT_EQ(simulation_screen(), SIM_PROVA);
    ASSERT_EQ(simulation_stage(), 2);
    ASSERT_EQ(simulation_leader(), simulation_player()); // Se player venceu
    ASSERT_STR_EQ(simulation_message(), menu_get_string(199)); // "Venceu a Prova do Líder"
}

void test_minigame_variant_data_integrity(void) {
    // MIN-02: Validar se todas as variantes do DAT têm strings 102+ correspondentes
    for(int i=0; i<MINIGAME_VARIANT_COUNT; i++) {
        const MinigameVariant* v = &minigame_variants[i];
        ASSERT_NOT_NULL(menu_get_string(102 + i)); // String existe
        ASSERT_GT(v->duration, 0);
        ASSERT_LT(v->type, MINIGAME_TYPE_COUNT);
        // Pesos de atributos somam 100% ou similar?
        int sum=0; for(int a=0;a<8;a++) sum+=v->attr_weight[a];
        ASSERT_EQ(sum, 100); // (inferência: normalização)
    }
}

void test_npc_performance_scaling(void) {
    // MIN-09: NPC com atributo max vence NPC com min em prova correspondente
    MinigameVariant v = { .type=MINIGAME_QUIZ, .attr_weight={0,0,100,0,0,0,0,0} }; // Só Inteligência
    MinigameState* ms = minigame_init(&v, -1); // Sem player
    // Setup NPC 0: Inteligência 5 (max), NPC 1: Inteligência 1 (min)
    roster_set_attr(0, ATTR_INTELIGENCIA, 5);
    roster_set_attr(1, ATTR_INTELIGENCIA, 1);
    ms->npc_ids[0]=0; ms->npc_ids[1]=1; ms->npc_count=2;

    for(int i=0; i<v.duration*60; i++) minigame_step(ms, 1.0f/60.0f, NULL);
    ASSERT_GT(ms->scores[0], ms->scores[1]); // NPC 0 fez mais pontos
}

void test_paredao_screen_click_regions(void) {
    // UI-03/UI-04: Hitboxes fiéis ao original (coordenadas hardcoded no código)
    // Stage 0: Botão Continuar (237,425,166,30)
    ASSERT_TRUE(point_in_rect(300,440, 237,425,166,30));
    ASSERT_FALSE(point_in_rect(200,440, 237,425,166,30));

    // Stage 1: Região Prova (230,165,180,108)
    ASSERT_TRUE(point_in_rect(300,200, 230,165,180,108));
    ASSERT_FALSE(point_in_rect(200,200, 230,165,180,108));

    // Seleção (SIM_SELECT): Grid 4x3, cell 78x99, gap 6, left 30, top 107
    // Participante 5 (row 1, col 1) -> x=30+78=108, y=107+99=206
    ASSERT_EQ(simulation_selected(), -1);
    paredao_screen_click(120, 220); // Dentro da célula 5
    ASSERT_EQ(simulation_selected(), 5);
}

void test_profile_attribute_display(void) {
    // PRF-01: Verificar se profile_render stage 1 mostra atributos corretos
    simulation_init(2002);
    simulation_choose(0); // Player 0
    // Forçar stage 1 em SIM_PROFILE (simular clique em "Iniciar" no profile?)
    // Verificar se r->attributes[a] desenha retângulos coloridos (0xff6a vs 0x318a)
    // Requer mock de window_draw_rect / font_draw_text
}
```

---

## 5. Próximos Passos Imediatos (Prioridade)

1.  **Extrair `DAT` original**: Obter tabela de provas (strings 102+, art_ids, tipos, pesos, durações). Sem isso, `MIN-02` bloqueia tudo.
2.  **Criar `minigame.c/h`**: Implementar `MIN-01` a `MIN-04` + `MIN-09` (esqueleto + NPC genérico).
3.  **Estender `simulation.c`**: `SIM-01` a `SIM-05` (gancho de estado).
4.  **Integrar `paredao_screen.c`**: `UI-01` a `UI-04` (ponte render/input).
5.  **Implementar 1 Variante Piloto** (ex: `QUIZ` - `MIN-06`): Mais simples para validar pipeline string/atributo/resultado.
6.  **Rodar `test_simulation_prova_flow`**.