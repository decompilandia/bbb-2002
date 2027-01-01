# Frente 3 — EVENTOS: festa, Big Fone e anjo no ciclo

## 1. Evidência nas strings originais (FATO)

Lido `analysis/fidelidade-festa.md`, `analysis/fidelidade-bigfone.md` e
`analysis/fidelidade-anjo.md` (corpus de `extracted/strings.txt`, 313 linhas,
IDs 0–470 com lacunas):

- **Festa/party:** nenhum ID contém "festa", "party", "balada", "celebração",
  "aniversário", "bebida" ou "convidar para festa". Nenhum gatilho, duração ou
  efeito de festa tem prova na tabela. IDs vizinhos de lazer são apenas
  **469** `%sNadando na piscina`, **470** `%sRelaxando na Hidromassagem` e
  **384** `Dançar` — atividades individuais, não evento coletivo.
- **Big Fone:** nenhum ID contém "Big Fone", "fone", "telefone", "tocando",
  "atenda", "chamada" ou "produção". A enumeração de dias (**343–347**) e o
  calendário (**300–307**) não nomeiam Big Fone. Nenhuma mensagem/efeito tem
  prova.
- **Anjo/anjo/angel:** nenhum ID contém "anjo"/"angel"; o elenco **114–125**,
  os perfis **90–101** e as ações **380–398** não têm anjo. "Imunidade" também
  não aparece na tabela. O que existe é o rótulo de estado **450**
  `%sLíder da Semana` e os sufixos de Paredão **451** `%sParedão (Líder)` e
  **452** `%sParedão (Grupo)`; a leitura de que isso é imunidade interna é
  **inferência** do relatório de anjo, não fato de string.

Consequência de fidelidade máxima: **não existe texto original** para tema de
festa, mensagem de Big Fone ou anúncio de anjo. Os nomes de tema
(`Anos 80`, `Havaiana`, `Fantasia`, `Sertanejo`) e as quatro mensagens de
Big Fone que estavam em `src/party.c`/`src/bigfone.c` (rodada anterior) eram
**invenção** e foram removidos. `party_theme_name()` agora retorna `NULL`;
`bigfone_message_count()` retorna `0` e `bigfone_message_text()` retorna
`NULL`.

## 2. Integração no ciclo (INFERÊNCIA MARCADA)

`src/daycycle.h`/`src/daycycle.c` ganharam três eventos internos —
`DAYCYCLE_EVENT_FESTA` (alias `DAYCYCLE_EVENT_PARTY`),
`DAYCYCLE_EVENT_BIGFONE`, `DAYCYCLE_EVENT_ANGEL` (alias
`DAYCYCLE_EVENT_ANJO`) — e o disparo semanal abaixo, explicitamente marcado
como inferência no código:

| Evento | Quando dispara (inferência) | Módulo acionado |
|---|---|---|
| Festa | sábado, fase NOITE | `party_start(dia, 0)`, todos os ativos como convidados; `party_end()` na virada do dia |
| Big Fone | quarta, fase EVENING | `bigfone_ring(dia, hora, 0)`; `bigfone_clear()` na virada do dia |
| Anjo | sábado, fase AFTERNOON | `angel_grant(ativo determinístico, dia)` |

Nenhum horário, duração ou efeito acima foi provado pelas strings; são
reconstrução marcada para manter os módulos no ciclo sem inventar texto,
visual ou número de interface. Nenhuma string nova de UI entrou. Os nomes
internos de evento (`festa`, `bigfone`, `anjo`) são identificadores de
callback, não texto exibido.

## 3. Testes e verificação

Novos testes em `src/selftest.c` (seção 16) simulam uma semana a partir do dia
1 (terça, conforme `game_get_day_of_week()` e o manual): verificam que festa
dispara no dia 5/noite com convidados, Big Fone no dia 2/EVENING, anjo no dia
5/ALTERNOON com imunidade, e que não há tema nem mensagem inventados.

- `make` com `-Wall -Wextra`: sem avisos.
- `make test`: **77 passaram, 0 falharam**.
