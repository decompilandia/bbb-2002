# Tabela de Implementação — Ações → Sprites → Quando Usar
## BBB 2002 (base: dump de strings)

> **Advertência estrutural:** o dump analisado **não contém** nenhum índice numérico de sprite, nome de arquivo gráfico, tabela de frames ou mapeamento `ação → sprite`. Portanto, a coluna **"Índices de sprite"** está, para todas as linhas, como **NÃO EVIDENCIADO**. Nenhum offset, número ou nome foi inventado para preencher essa coluna.

---

## 1. Tabela principal

| # | Ação | Evidência textual (IDs de string) | Índices de sprite | Quando usar (condição de disparo) |
|---|------|-----------------------------------|-------------------|-----------------------------------|
| 1 | **Comer** | 412 `Comer`; ajuda 361–362; validação 378; status 466–468 | **Não evidenciado** | Ao acionar a entrada de menu 412. Sujeita à validação 378 (`Seu Nível de Alimentação está muito baixo para %s`) — bloquear se a necessidade estiver crítica. Estado pré-existente altera o texto/feedback: 466 (comida já preparada), 467 (comida preparada por %s), 468 (sem comida). |
| 2 | **Sentar** | 399 `Sentar`; ajuda 359–360; validação 377 | **Não evidenciado** | Ao acionar a entrada de menu 399. Repõe Nível de Energia (360). Sujeita à validação 377 (`Seu Nível de Energia está muito baixo para %s`). |
| 3 | **Deitar** | 400 `Deitar`; ajuda 359–360; validação 377 | **Não evidenciado** | Ao acionar a entrada de menu 400. Repõe Nível de Energia (360). Sujeita à validação 377. |
| 4 | **Convidar para Dormir** | 387 `Convidar para Dormir` | **Não evidenciado** | Ação social (bloco 380–393). Disparada como convite a outro personagem; sem string de validação de necessidade associada no dump. |
| 5 | **Ir ao Banheiro** | 410 `Ir ao Banheiro`; ajuda 363–364; validação 379 | **Não evidenciado** | Ao acionar a entrada de menu 410. Levanta Nível de Higiene (364). Sujeita à validação 379 (`Seu Nível de Higiene está muito baixo para %s`). |
| 6 | **Tomar Banho** | 411 `Tomar Banho`; ajuda 363–364; validação 379 | **Não evidenciado** | Ao acionar a entrada de menu 411. Levanta Nível de Higiene (364). Sujeita à validação 379. |
| 7 | **Nadar** | 415 `Nadar`; status 469 `%sNadando na piscina`; ajuda 357–358 | **Não evidenciado** | Ao acionar a entrada de menu 415. Exige estar na piscina. Estado em curso reportado pela string 469. Contribui para Nível de Motivação (357–358). |
| 8 | **Entrar** | 416 `Entrar`; status 469–470 | **Não evidenciado** | Ao acionar a entrada de menu 416. Ligada à transição para o estado de piscina/hidromassagem (469 / 470). Contribui para Nível de Motivação (357–358). |
| 9 | **Dançar** | 384 `Dançar` | **Não evidenciado** | Ao acionar a entrada de menu 384 (bloco social 380–393). Sem string de validação de necessidade e sem string de status dedicada no dump. |

---

## 2. Estados de personagem com string própria (gatilhos de animação)

Estas linhas **não são ações de menu**, mas estados reportados por string — logo, candidatas naturais a possuir sprite/loop próprio.

| Estado | String | Índices de sprite | Quando usar |
|--------|--------|-------------------|-------------|
| Comida preparada na mesa | 466 `%sJá tem comida preparada na mesa` | **Não evidenciado** | Exibir enquanto o estado de comida preparada persistir. |
| Comida preparada por personagem | 467 `%sComida preparada por %s` | **Não evidenciado** | Exibir quando a comida foi preparada por outro personagem. |
| Sem comida | 468 `%sSem comida` | **Não evidenciado** | Exibir quando não houver comida. |
| Nadando na piscina | 469 `%sNadando na piscina` | **Não evidenciado** | Exibir durante o estado de natação. |
| Relaxando na hidromassagem | 470 `%sRelaxando na Hidromassagem` | **Não evidenciado** | Exibir durante o estado de hidromassagem. |

---

## 3. Bloco de validação de pré-requisitos (aplica-se a todas as linhas acima)

| Necessidade | String de ajuda | String de bloqueio | Ações cobertas |
|-------------|-----------------|--------------------|----------------|
| Alimentação | 361–362 | 378 | Comer (412) |
| Energia | 359–360 | 377 | Sentar (399), Deitar (400) |
| Higiene | 363–364 | 379 | Ir ao Banheiro (410), Tomar Banho (411) |
| Motivação | 357–358 | — (não identificada no dump) | Nadar (415), Entrar (416), Dançar (384) |

---

## 4. Inferências (todas marcadas)

| Inferência | Base | Confiança |
|------------|------|-----------|
| Cada ação de menu (bloco 380–415) possui animação/sprite dedicada no motor. (inferência) | Padrão de simulação/point-and-click da época + existência de strings de estado visual (469, 470). | Alto (inferência) |
| `Sentar` (399) e `Deitar` (400) compartilham ou usam sprites genéricos de "descanso". (inferência) | A ajuda 360 agrupa as duas como repositoras de Energia. | Médio (inferência) |
| `Ir ao Banheiro` (410) e `Tomar Banho` (411) usam sprites/locais distintos (vaso vs. chuveiro). (inferência) | São entradas separadas no menu e a ajuda 364 as cita em alternativa ("Vá ao banheiro **ou** tome um banho"). | Alto (inferência) |
| `Nadar` (415) e `Entrar` (416) são fases da mesma animação (entrar → nadar). (inferência) | Proximidade de IDs + única string de estado "Nadando na piscina" (469). | Médio (inferência) |
| `Dançar` (384) é animação social que afeta Motivação e Relacionamentos. (inferência) | Está no bloco social (380–393) e a ajuda 357–358 associa "ações prazerosas" ao aumento de Motivação. | Médio (inferência) |
| Os estados 466–470 correspondem a sprites/loops próprios, e não apenas a texto de log. (inferência) | Formato `%s` indica interpolação em contexto de exibição ao jogador. | Médio (inferência) |
| A string 416 `Entrar` refere-se a entrar na piscina. (inferência) | Contexto das strings 357–358 e 469–470. | Médio (inferência) |

---

## 5. O que **não** consta no dump (limitação factual)

- Nenhum índice numérico de sprite (ex.: constantes de animação).
- Nenhum nome de arquivo de sprite/animção.
- Nenhuma tabela de mapeamento `ação → frame / sprite sheet`.
- Nenhuma string de debug/log revelando carregamento de sprite por ação.
- Nenhuma string de validação de Motivação equivalente a 377/378/379.

---

## 6. Pendências para completar a coluna "Índices de sprite"

1. Inspecionar o binário da engine (módulo de renderização / gerenciador de sprites) em busca de tabelas de frames.
2. Localizar assets auxiliares (arquivos de dados, planilhas de sprite, scripts de animação) que mapeiem `action_id → sprite_index`.
3. Rastrear o consumo das strings 399, 400, 410, 411, 412, 415, 416 e 384 no código: o ponto onde cada string é exibida deve estar colado ao handler que dispara a animação correspondente.
4. Rastrear o consumo das strings 466–470 para identificar os estados de personagem e seus sprites associados.