# Relatório — Análise das strings originais (BBB 2002)

## 0. Escopo e ressalvas metodológicas

- **FATO:** o corpus analisado é a tabela de strings fornecida (IDs 0–470), integralmente em português. Não há nenhuma string em inglês na tabela.
- **FATO:** a tabela é **parcial** — há lacunas numéricas evidentes (16→20, 27→30, 34→40, 43→50, 54→60, 64→70, 73→80, 88→90, 223→300, 312→328, 372→374, 416→450). Logo, toda "ausência" abaixo significa **ausente no trecho fornecido**, não necessariamente no binário completo.
- **FATO:** há duplicatas exatas em blocos distintos: "Créditos" (1 e 23), "Voltar" (25, 27, 342), "OK" (70–73, 348, 374), "Menu" (328 e 350), "Opções" (329 e 337), "Características/Relacionamentos/Popularidade" (308–310 e 351–353).
- **(inferência)** Essa duplicação sugere tabelas separadas por contexto de uso (menu principal vs. tela de ajuda), e não uma única lista global.

---

## 1. "prova"

**FATO — ocorrências da palavra "prova" na tabela fornecida:**

| ID | Texto |
|----|-------|
| 30 | `Prova do Líder` |
| 343 | `Prova da Escolha do Líder` |

**FATO — ocorrência falsa (substring):** o ID 364 contém "aprova" em "...é um hábito que pouca gente **aprova**." Não é o substantivo "prova".

**FATO — bloco contíguo do ID 30 (30–34):**
- 30 `Prova do Líder`
- 31 `Abrir Envelope`
- 32 `Clique no Envelope para saber quem será o Líder`
- 33 `O Líder desta semana é:`
- 34 `Aguarde os participantes`

**FATO — critérios de liderança (198–219):** 22 frases no formato "O Líder desta semana é quem...", cobrindo: autoavaliação (198), objeto pegado (199), personagem representado (200), carta (201, com as faces 202–213), menor/maior soma nos dados (214–215), coroa no balão (216), Rei (217), coroa no baú (218), pérola na concha (219).

**FATO — tipos de escolha correspondentes (80–88):** perfil (80), bolas (81), personagem (82), carta (83), trio de dados (84), balão (85), peça de xadrez (86), baú (87), concha (88). Há correspondência um-a-um com os grupos de critérios acima.

**(inferência)** O ID 30 é o rótulo da **fase/tela** da prova; o ID 343 é o **nome do evento/dia** ("Prova da Escolha do Líder"), que encadeia com 344–347 (`Dia da Votação do Líder`, `Dia da Votação do Grupo`, `Dia da Votação do Público`, `Dia da escolha do Vencedor do BBB`). A contiguidade 343→347 sugere um roteiro/calendário de eventos semanais.

**FATO:** não existe na tabela nenhum texto nomeando "prova da imunidade", "prova do anjo", "prova de resistência" ou similar.

---

## 2. "imunidade"

**FATO:** as cadeias "imunidade", "imune", "imunizar" **não ocorrem em nenhum ID** do trecho fornecido.

**FATO:** o que existe é modelagem por **rótulo de estado**, não por texto de imunidade:

| ID | Texto |
|----|-------|
| 450 | `%sLíder da Semana` |
| 451 | `%sParedão (Líder)` |
| 452 | `%sParedão (Grupo)` |
| 453 | `%sEliminado do BBB` |
| 454 | `%sEliminada do BBB` |
| 365 | `Quanto melhor o relacionamento com as pessoas, maior é chance de você escapar do Paredão.` |

**(inferência)** A "imunidade" no original **não é uma string de interface, e sim um estado interno**. Quem carrega o rótulo `%sLíder da Semana` (450) não é encaminhado ao Paredão; o Paredão é exibido com sufixo discriminando a origem da indicação — `(Líder)` (451) ou `(Grupo)` (452). A proteção é implícita na ausência do participante no fluxo de Paredão, não declarada em texto.

**(inferência)** Se algum código decompilado exibe "imunidade", trata-se provavelmente de **identificador interno** (nome de estado/enum/variável) e não de string de UI — a tabela de strings não contém o termo. Isso **não pode ser confirmado** apenas com esta tabela.

---

## 3. "anjo" / "angel"

**FATO:** nenhuma string da tabela contém "anjo", "anj", "angel", "anjo de guarda", "Anjinho" ou variação.

**FATO — o elenco de personagens é fechado em 12 entradas (114–125):** Rei, Rainha, Mago, Príncipe, Princesa, Bruxa, Padre, Cavaleiro Negro, Cavaleiro Branco, Arqueiro, Fada Rosa, Fada Azul. **Não há "Anjo".**

**FATO — os perfis de comportamento (90–101) também não incluem anything angelical:** Feliz, Mau-Humorado, Triste, Conversador, Dorminhoco, Desconfiado, Calado, Paquerador, Piadista, Chorão, Guloso, Estrategista.

**FATO — as ações sociais (380–398) não incluem gesto de "salvar"/"proteger"/"anjo":** Conversar, Contar Piada, Elogiar, Abraçar, Dançar, Paquerar, Beijar, Convidar para Dormir, Fazer Complô, Fofocar, Dar um Tempo, Reconciliar, Xingar, trair, Complô Contra, traição, roubo, complô, complô.

**FATO:** o jogo é 100% localizado em português; não há string bilíngue nem par PT/EN que explique uma forma "angel".

**(inferência — não verificável só com strings)** Se "anjo/angel" aparece no código decompilado, as hipóteses possíveis são: (a) nome interno de sprite/recurso/enum; (b) string localizada em **outro recurso** (arquivo de dados/script) fora desta tabela de strings; (c) artefato ou erro de leitura do decompilador. **Nenhuma dessas hipóteses pode ser confirmada ou descartada com base apenas na tabela fornecida.**

---

## 4. "quando"

**FATO — ocorrências (apenas duas):**

| ID | Posição da palavra | Texto |
|----|--------------------|-------|
| 364 | no meio da frase | `Falta de Higiene é um hábito que pouca gente aprova. Vá ao banheiro ou tome um banho de vez em quando para aumentar sua Higiene.` |
| 365 | início de frase | `Quando melhor o relacionamento com as pessoas, maior é chance de você escapar do Paredão.` |

**FATO:** ambos pertencem ao bloco de ajuda (349 `Ajuda`, 350–372), que é **prosa explicativa**, não lógica de jogo. Os IDs 351–368 são todos textos descritivos ("Nível de Aceitação:", "Nível de Motivação:", etc.) e 369–372 são atalhos de teclado.

**FATO:** não há string condicional do tipo "Quando...", "Se...", "A qualquer momento" funcionando como gatilho de jogo.

**(inferência)** A noção temporal/"quando" é coberta por **outros** IDs, não pela palavra "quando":

| Função temporal | IDs |
|---|---|
| Dia da semana | 300 `Dia`, 301–307 (Domingo…Sábado) |
| Duração configurável | 338 `Duração do Dia`, 339 `min` |
| Contagem regressiva | 464 `Tempo Restante: %02d:%02d` |
| Estado de tempo | 311 `Jogo Pausado`, 312 `Jogo Despausado` |
| Roteiro de eventos | 343–347 |

---

## 5. Encaixe das peças (visão de fluxo)

**FATO — blocos contíguos na tabela:**
- Prova/liderança: 30–34, critérios 198–219, tipos de escolha 80–88
- Votações: 40–43 (Líder), 50–54 (Grupo), 60–64 (Público + Vencedor)
- Roteiro de dias: 343–347
- Ajuda: 349–372
- Ações do jogador: 380–416
- Rótulos de estado: 450–470

**(inferência)** O ciclo semanal aparente é: **Prova (30) → Líder (33) → Voto do Líder (40) → Voto do Grupo (50) → Votação do Público (60) → Vencedor (64)**, com os nomes de dia em 343–347. A ordem é inferida pela contiguidade numérica dos blocos, não por prova de execução.

---

## 6. Resumo: FATO vs. (inferência)

| Item | FATO | (inferência) |
|---|---|---|
| **prova** | Só nos IDs 30 e 343; 364 é substring ("aprova") | 30 = rótulo de fase; 343 = nome de evento/dia |
| **imunidade** | Ausente da tabela; existem 450/451/452/453/454 e 365 | Imunidade é estado interno, não texto; líder não vai ao Paredão |
| **anjo/angel** | Ausente da tabela; elenco 114–125 não tem "Anjo"; ações 380–398 não têm gesto de salvar | Pode ser identificador interno, recurso externo ou erro do decompilador — **indeterminado** |
| **quando** | Só nos IDs 364 e 365, ambos em prosa de ajuda | Temporalidade é coberta por 300–307, 338–339, 464, 311–312, 343–347 |

---

## 7. Limitações

1. **A tabela é parcial** (lacunas de ID listadas na seção 0). Ausência aqui ≠ ausência no binário.
2. **Nenhum offset/endereço foi fornecido**, portanto não é possível afirmar em qual função ou tela cada string é referenciada.
3. **Ausência de string não prova ausência de lógica** — estados como "imunidade" podem existir como flags numéricas sem qualquer texto associado.
4. **Observação de integridade do volcado:** o ID 16 apresenta caractere corrompido (`sob licença  TV Globo Ltda.`), indicando problema de decodificação na extração. Isso não afeta as conclusões acima, mas recomenda reextrair a tabela com a codificação correta antes de qualquer análise definitiva.