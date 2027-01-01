# Relatório de Análise: Sprites de Ação (Comer/Dormir/Banho/Nadar/Dançar) - BBB 2002

## Resumo Executivo
As strings fornecidas **não contêm** índices numéricos de sprites, nomes de arquivos de sprite, tabelas de animação ou mapeamentos diretos de "índice de sprite → ação". O que existe são **textos de interface** (nomes de ações no menu, mensagens de feedback, pré-requisitos de necessidades) que referenciam as ações pelo nome textual.

---

## 1. Evidências Diretas (Fatos) — IDs das Strings

| Ação | Strings que citam a ação (ID: Texto) | Contexto |
|------|--------------------------------------|----------|
| **Comer** | 412: `Comer`<br>361-362: `Nível de Alimentação` / `Quando estiver com fome, você pode comer...`<br>378: `Seu Nível de Alimentação está muito baixo para %s`<br>466: `%sJá tem comida preparada na mesa`<br>467: `%sComida preparada por %s`<br>468: `%sSem comida` | Menu de ações (IDs 380-415), ajuda (355-368), validação de pré-requisito (375-379), status de comida (466-468). |
| **Dormir / Descansar** | 399: `Sentar`<br>400: `Deitar`<br>359-360: `Nível de Energia` / `Sentar numa cadeira ou deitar numa cama faz seu Nível de Energia aumentar.`<br>377: `Seu Nível de Energia está muito baixo para %s`<br>387: `Convidar para Dormir` | Ações de descanso (Sentar/Deitar) no menu 399-400; ajuda explica que elas repõem Energia; validação de Energia baixa; ação social "Convidar para Dormir". |
| **Banho / Higiene** | 410: `Ir ao Banheiro`<br>411: `Tomar Banho`<br>363-364: `Nível de Higiene` / `Vá ao banheiro ou tome um banho...`<br>379: `Seu Nível de Higiene está muito baixo para %s` | Duas ações distintas no menu (410, 411); ajuda cita ambas; validação de Higiene baixa. |
| **Nadar** | 415: `Nadar`<br>416: `Entrar` (provavelmente "Entrar na piscina")<br>469: `%sNadando na piscina`<br>470: `%sRelaxando na Hidromassagem`<br>357-358: `Nível de Motivação` / `entrar na piscina fazem seu Nível de Motivação aumentar` | Ação "Nadar" (415) e "Entrar" (416) no menu; strings de status 469-470 mostram estados na piscina/hidro; ajuda vincula piscina → Motivação. |
| **Dançar** | 384: `Dançar`<br>357-358: `Realizar ações prazerosas como... dançar... fazem seu Nível de Motivação aumentar` (inferido: dançar não está explícito na string 358, mas "ações prazerosas" cobre) | Ação listada no menu de interações sociais (380-393). |

> **Nota:** A string 358 cita explicitamente "tomar sol no jardim ou entrar na piscina". "Dançar" não aparece literalmente na ajuda, mas está no menu de ações (384).

---

## 2. O que **NÃO** existe nas strings (Limitações Factuais)

- **Nenhum ID numérico de sprite** (ex.: `SPRITE_EAT = 12`, `ANIM_SLEEP_START = 5`).
- **Nenhum nome de arquivo** (ex.: `spr_eat_01.png`, `anim_swim.dat`).
- **Nenhuma tabela de mapeamento** `ação → índice de frame / sprite sheet`.
- **Nenhuma string de debug/log** que mostre `Loading sprite index X for action Y`.

Portanto, **não é possível extrair "índices de sprites" a partir exclusivamente deste dump de strings**.

---

## 3. Inferências (Marcadas como Tal)

| Inferência | Base | Grau de Confiança |
|------------|------|-------------------|
| Cada ação do menu (IDs 380-415) possui uma **animação/sprite dedicada** no motor do jogo. | Padrão de jogos da época (point-and-click / simulação) + existência de strings de status visuais (469, 470). | Alto (inferência) |
| `Sentar` (399) e `Deitar` (400) compartilham ou usam sprites de "descanso" genéricos, pois a ajuda (360) trata ambas como repõem Energia. | Texto da ajuda agrupa as duas. | Médio (inferência) |
| `Ir ao Banheiro` (410) e `Tomar Banho` (411) usam sprites/locais diferentes (vaso vs. chuveiro). | São ações separadas no menu e a ajuda (364) cita "Vá ao banheiro **ou** tome um banho". | Alto (inferência) |
| `Nadar` (415) e `Entrar` (416) podem ser **estados da mesma animação** (entrar → nadar), dado o status 469 "Nadando na piscina". | Proximidade de IDs + string de status única para "nadando". | Médio (inferência) |
| `Dançar` (384) é uma animação social que afeta Motivação e Relacionamentos. | Está no bloco de ações sociais (380-393) e ajuda (358) diz "ações prazerosas... aumentam Motivação". | Médio (inferência) |

---

## 4. Conclusão

**Fato comprovado pelas strings:**  
O jogo expõe ao jogador cinco grupos de ações relevantes — **Comer (412), Dormir/Descansar (399, 400, 387), Banho/Higiene (410, 411), Nadar (415, 416), Dançar (384)** — cada uma com texto de menu, validação de necessidade (375-379) e, para algumas, strings de status visual (469-470).

**O que não está nas strings:**  
Qualquer referência a **índices de sprites, frames, arquivos gráficos ou tabelas de animação**. Esses dados residem em outros assets (código compilado, arquivos de recursos, scripts de animação) não incluídos no dump fornecido.

> **Recomendação:** Para obter os índices reais, analise o binário do jogo (engine de renderização / gerenciador de sprites) ou arquivos de dados auxiliares (ex.: `.dat`, `.spr`, `.ani`, scripts Lua/bytecode) que mapeiam `action_id → sprite_index`.