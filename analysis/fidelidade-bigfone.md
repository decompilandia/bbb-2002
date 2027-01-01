# Relatório — "Big Fone" no BBB 2002 (análise do corpus de strings fornecido)

## 1. Conclusão direta

**Não existe, no conjunto de strings fornecido, qualquer evidência do Big Fone.** Não há string com "Big Fone", "Fone", "Telefone", "Tocando", "Atenda", "Chamada", "Produção" ou equivalente. Portanto:

- **Não é possível provar** com este corpus *quando* o Big Fone toca, *quais mensagens* ele exibe, nem *quais efeitos* produz.
- Qualquer descrição desse comportamento a partir destes dados seria **invenção**, e por isso não é apresentada.

## 2. O que é fato (verificável no corpus fornecido)

**Fato 2.1 — Ausência de termos relacionados.** A lista fornecida cobre os IDs 0–470 (com lacunas, ver §3). Nenhum dos itens citados contém termos de telefonia/convocação. As únicas strings que mencionam um dispositivo de comunicação são as de interface, não de evento: nenhuma.

**Fato 2.2 — Não há string de efeito sonoro.** O corpus não contém nenhum identificador de som, música, toque ou efeito. O único item relacionado a áudio é a opção de menu:
- `340: Volume`

**Fato 2.3 — Enumeração de tipos de dia não inclui Big Fone.** As strings que nomeiam fases/dias do jogo são:
- `343: Prova da Escolha do Líder`
- `344: Dia da Votação do Líder`
- `345: Dia da Votação do Grupo`
- `346: Dia da Votação do Público`
- `347: Dia da escolha do Vencedor do BBB`

Nenhuma dessas cinco nomeia uma fase de telefone/convocação.

**Fato 2.4 — Calendário do jogo.** Existe contagem de dias com nomes de dias da semana:
- `300: Dia`, `301: Domingo`, `302: Segunda-Feira`, `303: Terça-Feira`, `304: Quarta-Feira`, `305: Quinta-Feira`, `306: Sexta-Feira`, `307: Sábado`

**Fato 2.5 — Mensagens de alerta existem e usam formatação com nome.** O padrão de "mensagem ao jogador" documentado no corpus é:
- `375: Seu Nível de Aceitação está muito baixo para %s`
- `376: Seu Nível de Motivação está muito baixo para %s`
- `377: Seu Nível de Energia está muito baixo para %s`
- `378: Seu Nível de Alimentação está muito baixo para %s`
- `379: Seu Nível de Higiene está muito baixo para %s`

**Fato 2.6 — Mensagens de estado/evento na casa usam prefixo `%s` (nome do participante).** Exemplos documentados:
- `465: %s%s está usando`
- `466: %sJá tem comida preparada na mesa`
- `467: %sComida preparada por %s`
- `468: %sSem comida`
- `469: %sNadando na piscina`
- `470: %sRelaxando na Hidromassagem`

**Fato 2.7 — Mensagens de resultado de prova/votação.** O corpus documenta o encadeamento de eventos com mensagem de abertura, espera e resultado:
- Prova do Líder: `30: Prova do Líder`, `31: Abrir Envelope`, `32: Clique no Envelope para saber quem será o Líder`, `33: O Líder desta semana é:`, `34: Aguarde os participantes`
- Voto do Líder: `40`, `41: Aguarde a escolha do Líder`, `42: Escolha o eliminado`, `43: O Escolhido do Líder foi:`
- Voto do Grupo: `50`, `51: Escolha o seu voto`, `52: Aguarde a escolha do Grupo`, `53: Votos computados`, `54: O Escolhido do Grupo foi:`
- Votação do Público: `60`, `61: Aguarde a votação do Público`, `62: votos`, `63: O Eliminado pelo Público foi:`
- Final: `64: O Vencedor foi:`, `220`, `221`, `222`, `223`

**Fato 2.8 — Interrupções documentadas são de menu/pausa, não de chamada.**
- `311: Jogo Pausado`, `312: Jogo Despausado`
- `330: Abandonar Jogo`, `331: Sair do Jogo`, `332: Continuar Jogo`, `333: Deseja realmente abandonar o jogo?`, `334: Deseja realmente sair do jogo?`, `335: Sim`, `336: Não`
- Atalhos: `369: - F1: Abre a Tela de Ajuda`, `370: - Print Screen: Salva a imagem da tela`, `371: - Esc: Abre o menu e pausa o jogo`, `372: - Pause: Pausa/Despausa o jogo`

## 3. Lacunas no corpus (importante para o alcance da conclusão)

**Fato 3.1 — A lista fornecida é parcial.** Há intervalos de IDs ausentes entre os itens listados:
`17–19`, `28–29`, `35–39`, `44–49`, `55–59`, `65–69`, `74–79`, `89`, `224–299`, `313–327`, `373`, `417–449`, e tudo a partir de `471`.

**Inferência 3.2** — Como existem lacunas, a ausência de "Big Fone" no trecho fornecido **não prova** que o recurso não exista no jogo original. Prova apenas que **não está neste trecho**. As lacunas mais relevantes para a pergunta são `224–299`, `313–327`, `373`, `417–449` e o intervalo acima de `470`.

**Inferência 3.3** — Os IDs parecem agrupados por bloco temático (0–16 créditos/perfil, 20–27 menus, 30–34 prova, 40–43 líder, 50–54 grupo, 60–64 público, 70–73 OK, 80–197 criação de perfil, 198–219 frases de prova, 220–223 finais, 300–312 HUD/pausa, 328–342 opções, 343–348 dias, 349–372 ajuda, 374–398 alertas/relacionamentos, 399–416 ações, 450–470 HUD). **Inferência:** um evento como o Big Fone, se existisse, tenderia a ocupar um bloco próprio — possivelmente em uma das lacunas. Isso é apenas hipótese de organização, **não evidência**.

## 4. O que o corpus permite afirmar sobre "mensagens" e "efeitos" em geral

**Fato 4.1 — Padrão de mensagem de evento:** o jogo comunica eventos ao jogador por texto com `%s` para nome/colorização (IDs 465–470) e por caixas de confirmação com `OK` (IDs `70`, `71`, `72`, `73`, `348`, `374`) e `Sim`/`Não` (IDs `335`, `336`).

**Fato 4.2 — Padrão de "evento com espera":** para cada evento há par instrução + espera (IDs `32`+`34`, `41`, `52`, `61`).

**Inferência 4.3** — Esses dois padrões são os mecanismos de comunicação de evento disponíveis no corpus. **Não há qualquer string que ligue esses padrões a um telefone.** Aplicá-los ao Big Fone seria especulação.

## 5. O que NÃO se pode afirmar (limites explícitos)

- **Não se pode afirmar** em que momento do jogo o Big Fone toca.
- **Não se pode afirmar** qual texto ele exibe.
- **Não se pode afirmar** que ele exista na versão analisada.
- **Não se pode afirmar** nada sobre sons/efeitos: o corpus não contém recursos de áudio, apenas a opção `340: Volume`.
- **Não se pode afirmar** que o jogo *não tem* Big Fone — a lista é parcial (§3).

## 6. Como obter a evidência (próximos passos concretos)

1. **Extrair as lacunas do corpus**, em especial `224–299`, `313–327`, `373`, `417–449` e `>470`, e repetir a busca por: `Fone`, `Fone`, `Telefone`, `Tocando`, `Toca`, `Atenda`, `Chamada`, `Ligação`, `Produção`, `Big Brother`.
2. **Verificar recursos não-textuais:** tabelas de som/mídia e scripts de evento não aparecem em uma tabela de strings; a evidência de "efeitos" teria de vir do formato de áudio e das tabelas de sprite/animção, não daqui.
3. **Rastrear o uso dos IDs de dia (`343`–`347`) e de calendário (`300`–`307`)** no código: a sequência de dias é o ponto natural onde um evento programado seria disparado. Isso exige o binário/código, não as strings.
4. **Conferir a ajuda do jogo** (`349`–`372`): o corpus lista apenas `369`–`372` como atalhos; se o Big Fone tivesse atalho próprio, apareceria aqui — **fato observável neste trecho**, mas novamente limitado pela parcialidade da lista.

---

**Resumo em uma linha:** o corpus fornecido documenta com IDs claros provas, votações, dias, opções, ajuda, alertas de nível e mensagens de estado (`30`–`64`, `300`–`312`, `328`–`372`, `374`–`416`, `450`–`470`), mas **não contém nenhuma string que evidencie o Big Fone**; qualquer detalhe sobre disparo, mensagem ou efeito dele permanece **não demonstrado**.