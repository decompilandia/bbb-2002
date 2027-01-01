# Análise — Cozinha / Inventário / Mercado no BBB 2002
### Base: exclusivamente a tabela de strings fornecida (IDs 0–470)

---

## 0. Metodologia e limites do que pode ser provado

**Convenção usada neste relatório:**
- **[FATO]** = observável diretamente no texto/ID citado.
- **[INFERÊNCIA]** = leitura provável, não comprovada pela tabela de strings.

**Limite estrutural importante [FATO]:** a lista fornecida **não é contígua**. Existem lacunas nos IDs: `17–19`, `28–29`, `35–39`, `44–49`, `55–59`, `65–69`, `74–79`, `89`, `224–299`, `313–327`, `373`, `417–449`, e a lista termina em `470`.
→ **[INFERÊNCIA]** Portanto, "ausência de string" nesta amostra **não prova** ausência da funcionalidade no jogo; pode haver strings não listadas (sobretudo nas faixas `224–299`, `313–327` e `417–449`, que são as maiores lacunas).

---

## 1. COZINHA / SISTEMA DE ALIMENTAÇÃO — existe e é bem documentado

Este é o **único** dos três sistemas do pedido que tem evidência direta na tabela.

### 1.1 Ações relacionadas (FATO)

| ID | String | Categoria |
|----|--------|-----------|
| 408 | `Cozinhar` | ação de cozinha |
| 412 | `Comer` | ação de consumo |
| 414 | `Roubar Comida` | ação de subtração de comida |
| 403 | `Varrer Cozinha` | ação de limpeza (cozinha = local) |
| 409 | `Lavar Roupa` | (vizinha, não-culinária) |

**Observação [FATO]:** `Cozinhar` (408) e `Comer` (412) são **strings separadas** — são duas ações distintas no menu, não uma ação só.
**Observação [FATO]:** `Cozinha` aparece apenas em `Varrer Cozinha` (403) — ou seja, a cozinha é nomeada como **local varredível**, no mesmo padrão de `Varrer Sala` (402), `Varrer Quarto Azul` (404), `Varrer Quarto Amarelo` (405), `Varrer Banheiro` (406).

### 1.2 A regra declarada dentro do próprio jogo (FATO — é texto literal)

O ID **362** é a documentação in-game da regra de alimentação:

> `Quando estiver com fome, você pode comer o que tiver na mesa ou então preparar algo no fogão para você e os demais moradores da casa comerem.`

Isso estabelece, por texto literal:
1. **[FATO]** Gatilho: estar com fome.
2. **[FATO]** Fonte A: **a mesa** (comida já pronta).
3. **[FATO]** Fonte B: **o fogão** (preparar).
4. **[FATO]** Alcance: "para você **e os demais moradores** da casa" → a comida preparada é **compartilhada**, não individual.

**Comparação [FATO]:** os outros medidores têm o mesmo formato de ajuda, o que confirma que 362 é a "regra oficial" de alimentação:
- 356 → Aceitação ("Varrer a casa ou exibir seu físico enquanto faz exercícios")
- 358 → Motivação ("tomar sol no jardim ou entrar na piscina")
- 360 → Energia ("Sentar numa cadeira ou deitar numa cama")
- 364 → Higiene ("Vá ao banheiro ou tome um banho")

### 1.3 Estados da comida na mesa (FATO das strings / INFERÊNCIA do modelo)

Três strings formam um conjunto fechado e mutuamente exclusivo:

| ID | String |
|----|--------|
| 466 | `%sJá tem comida preparada na mesa` |
| 467 | `%sComida preparada por %s` |
| 468 | `%sSem comida` |

- **[FATO]** Existem exatamente **três estados textuais** de comida: (a) há comida, (b) há comida e o autor é identificável, (c) não há comida.
- **[FATO]** 467 tem **dois** `%s` — o segundo é claramente o autor do preparo ("Comida preparada por %s").
- **[FATO]** 466 começa com "**Já** tem", formulação típica de verificação pré-ação.
- **[INFERÊNCIA]** O modelo de dados é de **um único slot de comida compartilhada na mesa** (estado booleano + autor), **não** de uma lista/pilha de porções. Se houvesse inventário de comida, esperaríamos um contador (`%d`) ou plural — não há nenhum.
- **[INFERÊNCIA]** O "Já" de 466 sugere que **preparar comida quando já existe comida na mesa é bloqueado ou avisado** — ou seja, a mesa comporta uma preparação por vez.
- **[INFERÊNCIA]** O prefixo `%s` em 466–468 segue o padrão de 450–458 (`%sLíder da Semana`, `%sVocês estão brigados`), onde `%s` é o nome/tag do participante ou um marcador de cor. Não é possível determinar qual dos dois só com as strings.

### 1.4 O medidor de alimentação e a penalidade (FATO)

| ID | String | Papel |
|----|--------|-------|
| 361 | `Nível de Alimentação:` | rótulo |
| 462 | `Nível de Alimentação: %d` | HUD — valor **inteiro** |
| 378 | `Seu Nível de Alimentação está muito baixo para %s` | aviso/bloqueio |

- **[FATO]** 462 usa `%d` → o nível é exibido como **inteiro**, não como barra de texto nem fração.
- **[FATO]** 378 pertence a um **bloco de 5 mensagens idênticas em estrutura** (375–379), uma por medidor: Aceitação (375), Motivação (376), Energia (377), Alimentação (378), Higiene (379).
- **[INFERÊNCIA]** O `%s` final de 375–379 é o **nome da ação que o jogador tentou executar** ("... está muito baixo para *Cozinhar*"), funcionando como mensagem de **bloqueio de ação por nível insuficiente**. A tabela não permite confirmar se a ação é bloqueada ou apenas avisada.

### 1.5 Cozinha ligada a outros medidores (FATO)

- **[FATO]** `Varrer Cozinha` (403) existe como ação.
- **[FATO]** 356 afirma que "Varrer a casa ... são maneiras de aumentar o seu Nível de Aceitação".
- **[INFERÊNCIA]** Logo, a cozinha é um dos locais que alimentam o medidor de **Aceitação**, e não de Alimentação — são dois sistemas distintos que coincidem no mesmo cômodo.

### 1.6 Adquisição de comida sem loja (FATO por ausência + inferência)

As **únicas** vias de obtenção de comida nomeadas na tabela são:
1. mesa (362, 466, 467) — 2. fogão/Cozinhar (362, 408) — 3. **Roubar Comida** (414).

**[FATO]** Não existe em nenhum ID da lista uma string de compra, preço, moeda ou loja (ver §3).
**[INFERÊNCIA]** O sistema de comida do original é **fechado/autossuficiente**: produzir, consumir e subtrair de terceiros — sem economia monetária.

---

## 2. INVENTÁRIO — **nenhuma evidência na tabela**

**[FATO]** Não existe **nenhum** ID na lista fornecida contendo: `Inventário`, `Item`, `Objeto`, `Mochila`, `Possui`, `Carregar`, `Usar item`, ou qualquer nome de item colecionável.

**[FATO]** O que **existe** e é o mais próximo:

| ID | String | Por que parece inventário |
|----|--------|---------------------------|
| 465 | `%s%s está usando` | dois `%s` — sujeito + objeto "usado" |
| 416 | `Entrar` | ação genérica sem objeto nomeado |
| 408/412/414 | Cozinhar / Comer / Roubar Comida | envolvem um "recurso" (comida) |

**[INFERÊNCIA]** 465 (`%s%s está usando`) indica que **existem objetos utilizáveis** no jogo e que há uma mensagem genérica de anúncio "Fulano está usando AlgumaCoisa". Mas como **nenhum nome de objeto aparece na tabela**, ou (a) os objetos são representados graficamente sem texto, ou (b) seus nomes estão nas faixas não listadas (`224–299`, `313–327`, `417–449`).

**[INFERÊNCIA]** As listas de 12 opções dos minijogos (126–197) **não** são inventário: são escolhas de uma única rodada da Prova do Líder, conforme mostram os desfechos 198–219 ("O Líder desta semana é quem..."). Não há string de posse permanente.

**Conclusão [FATO]:** com base **somente** nesta tabela, **não é possível afirmar que o jogo possui sistema de inventário**.

---

## 3. MERCADO — **nenhuma evidência na tabela**

**[FATO]** Verificação por campos esperados de um sistema de mercado — todos **ausentes**:

| Campo esperado | Presente? |
|---|---|
| `Mercado`, `Loja`, `Armazém`, `Despensa` | **não** |
| `Comprar`, `Vender`, `Trocar` | **não** |
| `Dinheiro`, `Moedas`, `Pontos`, `Prêmio`, `R$` | **não** |
| `Preço`, `Custo`, `Custo: %d` | **não** |
| `Estoque`, `Disponível` | **não** |

**[FATO]** As únicas strings com conotação econômica/desvio são:

| ID | String |
|----|--------|
| 414 | `Roubar Comida` |
| 396 | `roubo` |
| 388 | `Fazer Complô` |
| 394 | `Complô Contra` |
| 395 | `traição` |
| 397 / 398 | `complô` / `complô` (duplicadas) |

**[INFERÊNCIA]** 394–398 parecem ser um **prompt + lista de tipos de complô** ("Complô Contra" seguido de alvos/tipos: traição, roubo, complô). O fato de `complô` aparecer **duas vezes** (397 e 398) e de `Créditos` (1 e 23), `Voltar` (25 e 27), `OK` (70–73, 348, 374), `Menu` (328 e 350), `Opções` (329 e 337) também se repetirem, indica que **a tabela não é deduplicada** — cada tela/módulo tem suas próprias entradas.

**Conclusão [FATO]:** com base **somente** nesta tabela, **não há evidência de sistema de mercado**. O "mercado" de comida do jogo, se existe, é informal (mesa + fogão + roubo).

---

## 4. NÚMEROS — o que a tabela comprova

### 4.1 Formatos numéricos presentes (FATO)

| ID | String | O que prova |
|----|--------|-------------|
| 457 | `%sRelacionamento: %d` | relacionamento é inteiro |
| 459 | `Nível de Aceitação: %d` | medidor inteiro |
| 460 | `Nível de Motivação: %d` | medidor inteiro |
| 461 | `Nível de Energia: %d` | medidor inteiro |
| 462 | `Nível de Alimentação: %d` | **medidor de comida é inteiro** |
| 463 | `Nível de Higiene: %d` | medidor inteiro |
| 464 | `Tempo Restante: %02d:%02d` | **relógio de dois campos, zero-padded** |
| 62 | `votos` | contador do público |
| 339 | `min` | unidade da duração do dia |
| 6 | `anos` | unidade da idade |

**[INFERÊNCIA]** `%02d:%02d` em 464 é o padrão `MM:SS` (minutos:segundos), coerente com a opção `Duração do Dia` (338) + unidade `min` (339).

### 4.2 Estruturas de contagem verificáveis (FATO — contagem direta dos IDs)

| Bloco | IDs | Contagem |
|---|---|---|
| Atributos do participante (8–15) | Carisma, Humor, Comunicativo, Caráter, Preparo Físico, Libido, Higiene, Emocional | **8** |
| Personalidades (90–101) | Feliz … Estrategista | **12** |
| Bolas (102–113) | Bola Vermelha Escura … Bola Amarela | **12** |
| Peças nomeadas (114–125) | Rei … Fada Azul | **12** |
| Cartas genéricas (126–137) | Carta 1 … Carta 12 | **12** |
| Trios de dados (138–149) | Trio de dados 1 … 12 | **12** |
| Balões (150–161) | Balão 1 … 12 | **12** |
| Peças de xadrez genéricas (162–173) | Peça de xadrez 1 … 12 | **12** |
| Baús (174–185) | Baú 1 … 12 | **12** |
| Conchas (186–197) | Concha 1 … 12 | **12** |
| Naipes/valores (202–213) | Ás, Dois, Três, Quatro, Cinco, Seis, Sete, Oito, Nove, Dez, Valete, Dama | **12** |
| Dias da semana (301–307) | Domingo … Sábado | **7** |
| Tipos de dia especial (343–347) | Prova da Escolha do Líder … escolha do Vencedor | **5** |
| Prompts de escolha (80–88) | perfil + 8 minijogos | **9** |
| Avisos de nível baixo (375–379) | um por medidor | **5** |
| Locais varridos (402–406) | Sala, Cozinha, Quarto Azul, Quarto Amarelo, Banheiro | **5** |

**[FATO]** O padrão **12** se repete em **oito** blocos consecutivos (126–197) — é a estrutura fixa dos minijogos da Prova do Líder.
**[FATO]** 114–125 (peças nomeadas) e 162–173 (peças genéricas) têm a mesma contagem (12): **[INFERÊNCIA]** a tela de escolha mostra rótulo genérico ("Peça de xadrez 7") e o desfecho (217: "quem encontrou o Rei") mostra o valor real. Mesma lógica para 126–137 ("Carta 7") vs 202–213 ("Sete.").

### 4.3 Regras numéricas da Prova do Líder (FATO)

| ID | Regra literal |
|----|---------------|
| 214 | `...somou o menor número de pontos nos dados.` |
| 215 | `...somou o maior número de pontos nos dados.` |
| 216 | `...encontrou a coroa dentro do balão.` |
| 217 | `...encontrou o Rei.` |
| 218 | `...encontrou a coroa dentro do baú.` |
| 219 | `...encontrou a pérola dentro da concha.` |

**[FATO]** Dados: **trio** de dados (84, 138–149), critério = **soma**, com dois resultados possíveis (menor/maior).
**[FATO]** Balão, baú e concha: cada um contém **um** item-alvo específico (coroa / coroa / pérola).
**[FATO]** Não há em nenhum ID um valor numérico de pontos, pontuação máxima ou limite.

### 4.4 O que **NÃO** está nas strings (FATO por ausência)

Para o sistema de cozinha especificamente, **nenhum** destes números aparece na tabela:

- quanto o nível de Alimentação **decai** por unidade de tempo;
- quanto **sobe** ao comer / ao cozinhar;
- quantas **porções** a mesa comporta;
- duração de `Cozinhar`;
- se `Roubar Comida` tem chance de falha/punição;
- limiar numérico do "muito baixo" de 378.

**[FATO]** Todos os medidores usam `%d` **sem** nenhum número literal associado na tabela.
**[INFERÊNCIA]** Esses valores são **constantes numéricas no código/dados**, não strings — logo, **não podem ser recuperados a partir desta lista**. Qualquer número citado para decaimento/porções seria inventado.

---

## 5. Organização da tabela (FATO + INFERÊNCIA)

**[FATO]** Os IDs se agrupam em blocos com lacunas regulares: `0–16`, `20–27`, `30–34`, `40–43`, `50–54`, `60–64`, `70–73`, `80–88`, `90–101`, `102–113`, `114–125`, `126–137`, `138–149`, `150–161`, `162–173`, `174–185`, `186–197`, `198–223`, `300–312`, `328–342`, `343–348`, `349–374`, `375–398`, `399–416`, `450–470`.

**[FATO]** Cada bloco é semanticamente coerente (ex.: 30–34 = Prova do Líder; 40–43 = Voto do Líder; 50–54 = Voto do Grupo; 60–64 = Votação do Público).

**[INFERÊNCIA]** A numeração foi **reservada por módulo/tela**, com espaçamento para crescimento — o que explica as duplicatas (`OK` em 70–73, 348, 374) e reforça que a tabela reflete **agrupamento por tela**, não por ordem de uso.

**[INFERÊNCIA]** A faixa `399–416` é o **menu de ações do cômodo** (Sentar, Deitar, Varrer, Fazer Exercícios, Cozinhar, Lavar Roupa, Ir ao Banheiro, Tomar Banho, Comer, Falar com o Público, Roubar Comida, Nadar, Entrar) — é onde a cozinha vive. A faixa `450–470` é o **HUD/status da casa**. A faixa `375–398` é **avisos + ações sociais**.

---

## 6. Resumo executivo

| Sistema | Evidência na tabela | Veredito |
|---|---|---|
| **Cozinha / Alimentação** | **Forte**: 362 (regra literal), 408, 412, 414, 403, 466, 467, 468, 462, 361, 378, 465 | **Existe.** Regra: fome → comer da mesa **ou** preparar no fogão para todos; mesa tem 3 estados (pronta / pronta-por-X / sem comida); medidor inteiro; aviso de nível baixo; comida pode ser roubada. |
| **Inventário** | **Nenhuma** string de item, posse ou bolsa. Só 465 (`%s%s está usando`) sugere objetos utilizáveis. | **Não comprovado.** Ausência na amostra ≠ ausência no jogo (lacunas 224–299, 313–327, 417–449). |
| **Mercado** | **Nenhuma** string de loja, compra, preço ou moeda. | **Não comprovado.** A única via de obtenção fora de mesa/fogão é `Roubar Comida` (414). |
| **Números** | Formatos `%d` (457, 459–463), `%02d:%02d` (464), `min` (339), `votos` (62), `anos` (6); estruturas de 12/8/7/5 (contagens diretas). | **Comprovado:** medidores inteiros, relógio MM:SS, 12 opções por minijogo, 12 naipes, 7 dias, 5 tipos de dia. **Não comprovado:** qualquer constante de balanceamento (decaimento, porções, limiares). |

**Advertência final:** nenhum offset, endereço, nome de função ou constante numérica foi inferido a partir de bytes — a análise usa **somente** os IDs e textos fornecidos. Tudo que está marcado como **[INFERÊNCIA]** é leitura de intenção a partir do texto, não dado extraído do binário.