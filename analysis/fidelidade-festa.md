# Relatório — Análise das strings do BBB 2002 quanto à mecânica "festa/party"

## 0. Veredito resumido

**Não existe, na amostra de strings fornecida, qualquer ID cujo conteúdo se refira a "festa", "party", "balada", "celebração", "convite para festa" ou equivalente.**

Consequência direta: **não é possível provar, com base nesta tabela, quando uma "festa" dispara, quanto dura, nem quais efeitos produz.** Qualquer resposta com esses três itens, baseada apenas neste material, seria inventada.

Abaixo separo rigorosamente o que é **FATO** (verificável na lista colada) do que é **(inferência)**.

---

## 1. Escopo e limitação da amostra (FATO)

A lista colada **não é uma tabela completa**. Há lacunas numéricas evidentes entre os IDs presentes:

| Faixa presente | Lacuna observada |
|---|---|
| 0–16 | 17–19 ausentes |
| 20–27 | 28–29 ausentes |
| 30–34 | 35–39 ausentes |
| 40–43 | 44–49 ausentes |
| 50–54 | 55–59 ausentes |
| 60–64 | 65–69 ausentes |
| 70–73 | 74–79 ausentes |
| 80–88 | 89 ausente |
| 90–223 | (contígua) |
| 300–312 | 313–327 ausentes |
| 328–372 | 373 ausente |
| 374–416 | 417–449 ausentes |
| 450–470 | 471+ não listado (lista truncada) |

**FATO:** a ausência de "Festa" nesta amostra **não prova** que a palavra não exista no executável original. As lacunas 313–327, 417–449 e 224–299 são justamente faixas grandes e não inspecionadas.

**(inferência)** A numeração por blocos de 10 (0, 20, 30, 40, 50, 60, 70, 80, 90, 300, 328, 374, 450) sugere organização por módulo/tela, e não por ordem de uso. Se uma mecânica de "festa" existisse, **(inferência)** ela tenderia a ficar em um bloco próprio — candidatos plausíveis pelas lacunas: 313–327 (vizinho de 300–312, que é o bloco de HUD/abastras/status) ou 417–449 (vizinho do bloco de ações 380–416 e das mensagens de status 450–470). Isso é apenas direcionamento de onde procurar, **não é evidência**.

---

## 2. Busca lexical — o que existe e o que não existe (FATO)

### 2.1 Termos pesquisados e resultado

| Termo pesquisado | Ocorrência na amostra |
|---|---|
| "Festa" | **nenhum ID** |
| "Party" | **nenhum ID** |
| "Balada" | **nenhum ID** |
| "Celebrar / Celebração" | **nenhum ID** |
| "Bebedeira / Bêbado / Bebida / Beber" | **nenhum ID** |
| "Música / Dançar em grupo" | apenas **384 "Dançar"** (ação individual) |
| "Convite / Convidar" | apenas **387 "Convidar para Dormir"** |
| "Aniversário" | **nenhum ID** |

### 2.2 Vizinhos lexicais mais próximos (FATO — são apenas isto)

- **384 "Dançar"** — ação social, no mesmo bloco de interações (380–398).
- **415 "Nadar"**, **416 "Entrar"** — ações de lazer/locais.
- **469 "%sNadando na piscina"** — mensagem de status.
- **470 "%sRelaxando na Hidromassagem"** — mensagem de status.
- **465 "%s%s está usando"** — mensagem genérica de ação em curso.

**FATO:** 469 e 470 são as únicas strings da amostra que descrevem uma atividade de lazer exibida como estado de participante. Nenhuma delas menciona grupo, festa ou evento coletivo.

---

## 3. "Quando dispara" (FATO: sem evidência)

Não há na amostra **nenhuma** string que funcione como gatilho, aviso ou anúncio de festa.

O que a amostra **mostra** como vocabulário de "disparo de evento" (FATO — isto existe):

- **Eventos de semana programados:** 343 "Prova da Escolha do Líder", 344 "Dia da Votação do Líder", 345 "Dia da Votação do Grupo", 346 "Dia da Votação do Público", 347 "Dia da escolha do Vencedor do BBB".
- **Sequência de telas de prova/liderança:** 30–34 ("Prova do Líder", "Abrir Envelope", "Clique no Envelope...", "O Líder desta semana é:", "Aguarde os participantes") e 40–43, 50–54, 60–64.
- **Disparo por nível baixo (única condição de gatilho explícita na amostra):** 375–379 — "Seu Nível de Aceitação/Motivação/Energia/Alimentação/Higiene está muito baixo para %s".
- **Confirmações de decisão:** 333 "Deseja realmente abandonar o jogo?", 334 "Deseja realmente sair do jogo?", com 335 "Sim" / 336 "Não".

**(inferência)** Se o jogo original tivesse um evento coletivo chamado "festa", seria de esperar uma string de anúncio no padrão de 465–470 (mensagens `"%s..."` de estado) ou no padrão de 343–347 (títulos de dia/evento). Nenhuma string nesse padrão, na amostra, tem esse conteúdo.

---

## 4. "Duração" (FATO: sem evidência de duração de festa)

A amostra contém **exatamente dois** elementos relacionados a tempo/duração, e **nenhum deles é de festa**:

1. **338 "Duração do Dia"** + **339 "min"** — dentro do bloco de opções (328–342: "Menu", "Opções", "Abandonar Jogo", "Sair do Jogo", "Continuar Jogo", "Sim", "Não", "Opções", "Duração do Dia", "min", "Volume", "Exibir Paredes", "Voltar").
2. **464 "Tempo Restante: %02d:%02d"** — contador no formato MM:SS.

**FATO:** 338/339 formam um par rótulo+unidade, o que indica uma **opção configurável de duração do dia, em minutos**.

**(inferência)** 464 é o display do cronômetro correspondente a essa configuração (rótulo + unidade + formato MM:SS coerentes). Isso é coerência estrutural, não prova.

**FATO:** não existe string alguma do tipo "Festa começa em X min", "A festa acabou", "Duração da festa".

---

## 5. "Efeitos" (FATO: o vocabulário de efeitos que existe)

Ainda que não haja festa, a amostra **documenta o sistema de efeitos** que qualquer evento do jogo usaria. Isso é FATO e serve de moldura:

### 5.1 Os cinco níveis (mensuráveis)
- Definições/ajuda: **355–364** (Aceitação 355/356, Motivação 357/358, Energia 359/360, Alimentação 361/362, Higiene 363/364).
- Exibição numérica: **459–463** ("Nível de Aceitação: %d", etc.).
- Limiar de falha: **375–379** ("... está muito baixo para %s").

### 5.2 Relacionamento
- **457 "%sRelacionamento: %d"** (valor numérico).
- **458 "%sVocês estão brigados"** (estado binário).
- **365** "Quanto melhor o relacionamento com as pessoas, maior é chance de você escapar do Paredão."
- **366** "Para melhorar o relacionamento com as pessoas é necessário conversar, contar piadas, etc."

### 5.3 Popularidade
- **308 / 353 "Popularidade"**.
- **367–368** — texto explicativo: o público "não gosta de ver as pessoas fazendo sempre as mesmas coisas e também não gosta de pessoas mau caráter", mas "dá mais atenção para as ações ocorridas mais recentemente".

### 5.4 Rótulos de estado (o "canal" onde um status de festa apareceria)
- **450 "%sLíder da Semana"**, **451 "%sParedão (Líder)"**, **452 "%sParedão (Grupo)"**, **453 "%sEliminado do BBB"**, **454 "%sEliminada do BBB"**, **455 "%sApaixonado (%s)"**, **456 "%sApaixonada (%s)"**.

**FATO:** 455/456 são os únicos rótulos de estado **parametrizados** (`%s` + `%s`), ou seja, o jogo já tem um mecanismo de "estado social com nome do parceiro".

**FATO:** nenhum rótulo em 450–456 corresponde a festa.

### 5.5 O conjunto de ações que produz efeitos (FATO)
Bloco social (380–398): Conversar, Contar Piada, Elogiar, Abraçar, Dançar, Paquerar, Beijar, Convidar para Dormir, Fazer Complô, Fofocar, Dar um Tempo, Reconciliar, Xingar, trair, Complô Contra, traição, roubo, complô, complô.

Bloco doméstico (399–416): Sentar, Deitar, Varrer, Varrer Sala, Varrer Cozinha, Varrer Quarto Azul, Varrer Quarto Amarelo, Varrer Banheiro, Fazer Exercícios, Cozinhar, Lavar Roupa, Ir ao Banheiro, Tomar Banho, Comer, Falar com o Público, Roubar Comida, Nadar, Entrar.

**FATO:** não há, entre 380–416, nenhuma ação de natureza coletiva/festiva. Todas são individuais ou dyádicas (par).

**Observação FATO:** 393 "trair", 395 "tração", 396 "roubo", 397 "complô", 398 "complô" estão em **minúscula**, diferentemente de todo o resto do bloco. **(inferência)** Isso sugere que são fragmentos usados em montagem de frase (ex.: "... praticou traição"), e não itens de menu.

---

## 6. Sobre a origem provável do termo "festa/party" (tudo é INFERÊNCIA)

Deixo explícito que **nada abaixo é evidência da tabela**:

- **(inferência)** O termo pode vir de **mods, ROM hacks, fan games ou traduções não oficiais** derivados do BBB 2002, que frequentemente adicionam eventos coletivos ausentes do original.
- **(inferência)** Pode ser confusão com **470 "Relaxando na Hidromassagem"** ou **469 "Nadando na piscina"**, que são as atividades de lazer agregadoras visíveis.
- **(inferência)** Pode ser confusão com o bloco de ações sociais **380–398** (Dançar, Beijar, Abraçar), que é o mais "social" do jogo.
- **(inferência)** Pode ser erro de leitura de "party" no sentido de facção/grupo — mas a tabela não traz nenhum uso de "partido"/"facção"; o mais próximo semanticamente é **"Grupo"** em 50–54 e 452, que é o coletivo votante, não uma festa.

---

## 7. O que seria necessário para provar a mecânica (FATO: lacunas a cobrir)

Para responder "quando dispara / duração / efeitos" com evidência real, seria preciso:

1. **Listar as faixas faltantes**, prioritariamente: **313–327**, **417–449**, **224–299**, **17–19**, **28–29**, **35–39**, **44–49**, **55–59**, **65–69**, **74–79**, **89**, **373**, e **tudo após 470**.
2. **Localizar a tabela de dispatch de ações** que referencia os IDs 380–416 — ela revelaria se existe uma ação não rotulada nesta amostra.
3. **Inspecionar a estrutura que produz 465–470** (`"%s%s está usando"`, `"%sNadando..."`, `"%sRelaxando..."`) — se houver um estado extra além de piscina/hidromassagem, ele exigiria uma string própria, que ainda não foi vista.
4. **Verificar 338/339** para confirmar se "Duração do Dia" é a única duração configurável ou se há outras.

---

## 8. Conclusão

- **FATO:** na amostra fornecida (IDs 0–470 com lacunas), **zero** strings mencionam festa/party.
- **FATO:** portanto, **não há prova** de gatilho, duração ou efeitos de uma mecânica "festa" no original, a partir deste material.
- **FATO:** os únicos conceitos de duração presentes são **338 "Duração do Dia" + 339 "min"** e o contador **464 "Tempo Restante: %02d:%02d"**.
- **FATO:** os únicos efeitos mensuráveis documentados são os cinco níveis (**355–364**, **459–463**, **375–379**), relacionamento (**457**, **458**, **365**, **366**) e popularidade (**308/353**, **367–368**).
- **(inferência)** A ausência é provavelmente um artefato da amostra parcial; as faixas **313–327** e **417–449** são os primeiros lugares a verificar antes de se afirmar qualquer coisa sobre a existência ou inexistência da mecânica no executável.