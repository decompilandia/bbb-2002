# Relatório — Frente 11: Confessionário/Diário (BBB 2002, DirectDraw 2D)

## 1. Estado atual (o que já existe)

Arquivo `diary.c` (com header `diary.h` inferido) implementa um **buffer circular de entradas de diário** em memória, sem dependência de DirectDraw nem de DAT.

- Estado global estático: `s_entries[DIARY_CAPACITY]`, `s_count`, `s_head`, `s_initialized`.
- Struct `DiaryEntry` (definida em `diary.h`, inferência de campos a partir do uso): `participant_id`, `day`, `hour`, `mood`, `text[DIARY_TEXT_MAX]`.
- `clamp_mood(int mood)`: limita humor a `[-100, 100]`.
- `logical_to_physical(int logical_index)`: mapeia índice lógico para físico; quando `s_count < DIARY_CAPACITY` é identidade, caso contrário aplica `(s_head + logical_index) % DIARY_CAPACITY`.
- `diary_init(void)`: zera `s_count`/`s_head`, marca `s_initialized = true`; idempotente.
- `diary_shutdown(void)`: zera e desmarca inicializado.
- `diary_clear(void)`: zera contadores mantendo inicializado.
- `diary_add(int participant_id, int day, int hour, int mood, const char *text)`: valida inicialização, `participant_id >= 0`, texto não nulo/vazio; insere em slot físico (append ou sobrescrita circular); copia texto com `strncpy` truncando em `DIARY_TEXT_MAX - 1` e terminando em `'\0'`; retorna `bool`.
- `diary_count(void)`: retorna `s_count` (0 se não inicializado).
- `diary_count_for(int participant_id)`: conta entradas de um participante iterando índices lógicos.
- `diary_get(int index)`: retorna `const DiaryEntry *` por índice lógico ou `NULL`.
- `diary_last_for(int participant_id)`: retorna última entrada (maior índice lógico) de um participante ou `NULL`.
- `diary_dump(const char *path)`: grava arquivo texto com linha `"%d %d %d %d %s\n"` (`day hour participant_id mood text`).

**O que NÃO existe ainda (inferência a partir do escopo da frente):** leitura de strings do DAT original, UI DirectDraw do confessionário, gatilho de evento, seleção de texto por contexto, integração com estado de jogo/participantes, persistência binária, validação de `day`/`hour`.

## 2. Lacunas concretas rumo a jogável fiel

Tudo abaixo é inferência salvo quando marcado como "a confirmar no DAT/manual".

1. **Fonte de textos não conectada.** `diary_add` recebe `const char *text` pronto, mas não há módulo que carregue strings originais do confessionário do DAT. Sem isso, textos são inventados em runtime (proibido pela frente). (inferência)
2. **Sem seleção contextual.** Não há função que escolha texto do DAT com base em `participant_id`, `day`, `hour`, `mood` ou evento. `diary_add` é genérico. (inferência)
3. **Sem gatilho de confessionário.** Não há ponto de chamada que decida quando um participante entra no confessionário e gera entrada. (inferência)
4. **Sem UI DirectDraw.** Nenhuma renderização de painel/texto do diário/confessionário em 2D. (inferência)
5. **Sem validação de ranges de `day`/`hour`.** `diary_add` aceita quaisquer inteiros. (inferência; a confirmar ranges do original)
6. **Persistência apenas texto.** `diary_dump` usa formato ad hoc; formato original de save (se houver) não está implementado. (inferência)
7. **Sem busca/filtro.** Não há `diary_find` por participante+dia ou por substring. (inferência)
8. **Sem integração com humor global.** `mood` é clampado mas não há ponte com sistema de humor do jogo. (inferência)
9. **Capacidade/texto máximo não verificados contra original.** `DIARY_CAPACITY` e `DIARY_TEXT_MAX` vêm do header; valores precisam ser confirmados no DAT/binário. (inferência)
10. **Sem testes automatizados.** Não há selftest cobrindo buffer circular, truncamento, contagens. (inferência)

## 3. Plano de implementação (itens independentes, um dono por arquivo)

| # | Item | Arquivo(s) a tocar | Dono sugerido | Descrição |
|---|------|--------------------|---------------|-----------|
| 1 | Confirmar constantes do original | `diary.h` | owner-diary-core | Validar `DIARY_CAPACITY`, `DIARY_TEXT_MAX` contra DAT/binário; documentar. |
| 2 | Adicionar validação de ranges | `diary.c` | owner-diary-core | Em `diary_add`, rejeitar `day < 0`/`hour` fora de `[0,23]` (a confirmar). |
| 3 | Loader de strings do DAT | `confessional_dat.c` / `confessional_dat.h` (novos) | owner-dat-loader | Carregar textos originais do confessionário do DAT; expor `confessional_dat_get_text(...)`. |
| 4 | Seleção contextual de texto | `confessional_select.c` / `.h` (novos) | owner-confessional-logic | Função que, dado contexto, retorna ponteiro para texto do DAT (sem inventar). |
| 5 | Gatilho de evento | `game_events.c` (ou equivalente) | owner-game-loop | Chamar seleção + `diary_add` quando evento de confessionário ocorrer. |
| 6 | UI DirectDraw do diário | `render_diary.c` / `.h` (novos) | owner-render-2d | Renderizar entradas via DirectDraw 2D. |
| 7 | Persistência fiel | `diary.c` + `savegame.c` | owner-save | Substituir/estender `diary_dump` por formato original (a confirmar). |
| 8 | Busca/filtro | `diary.c` | owner-diary-core | Adicionar `diary_find_last(participant_id, day)` etc. |
| 9 | Selftests | `selftest_diary.c` (novo) | owner-tests | Asserts nomeados (ver seção 4). |

## 4. Testes de selftest sugeridos (asserts nomeados)

Em `selftest_diary.c`, usar `diary_init()` antes de cada caso e `diary_shutdown()` depois.

- `assert_diary_init_idempotent`: chamar `diary_init()` duas vezes; `diary_count() == 0`.
- `assert_diary_add_basic`: `diary_add(1, 2, 14, 50, "ola") == true`; `diary_count() == 1`; `diary_get(0)->participant_id == 1`.
- `assert_diary_add_rejects_null_text`: `diary_add(1,1,1,0,NULL) == false`.
- `assert_diary_add_rejects_empty_text`: `diary_add(1,1,1,0,"") == false`.
- `assert_diary_add_rejects_negative_participant`: `diary_add(-1,1,1,0,"x") == false`.
- `assert_diary_clamp_mood_high`: entrada com mood 200 resulta `diary_get(0)->mood == 100`.
- `assert_diary_clamp_mood_low`: entrada com mood -200 resulta `diary_get(0)->mood == -100`.
- `assert_diary_text_truncation`: texto com `DIARY_TEXT_MAX + 5` chars; `strlen(diary_get(0)->text) == DIARY_TEXT_MAX - 1` e último char `'\0'`.
- `assert_diary_count_for`: adicionar 2 entradas do participante 3 e 1 do 4; `diary_count_for(3) == 2`, `diary_count_for(4) == 1`, `diary_count_for(99) == 0`.
- `assert_diary_last_for`: última entrada do participante 3 é a segunda adicionada.
- `assert_diary_last_for_none`: `diary_last_for(999) == NULL`.
- `assert_diary_get_bounds`: `diary_get(-1) == NULL`, `diary_get(diary_count()) == NULL`.
- `assert_diary_circular_overwrite`: adicionar `DIARY_CAPACITY + 1` entradas distintas; `diary_count() == DIARY_CAPACITY`; `diary_get(0)` corresponde à segunda entrada adicionada (sobrescrita do slot 0).
- `assert_diary_logical_order_after_wrap`: após wrap, `diary_get(i)` retorna entradas em ordem de inserção lógica.
- `assert_diary_clear`: após adds, `diary_clear()`; `diary_count() == 0`; `diary_get(0) == NULL`.
- `assert_diary_shutdown_blocks`: após `diary_shutdown()`, `diary_add(...)` retorna `false` e `diary_count() == 0`.
- `assert_diary_dump_roundtrip` (inferência): `diary_dump` em arquivo temporário; verificar número de linhas == `diary_count()`.

> Nota: asserts de integração com DAT/UI ficam para frentes específicas; aqui cobre apenas o núcleo `diary.c`. Qualquer texto usado nos testes deve ser placeholder de teste, nunca apresentado como texto original do jogo.

## 5. Execução da frente 11 — evidência e resultado

### Evidência no original
- **FATO** — `extracted/BBB.DAT`, seção `[STRINGS]`: 313 registros, IDs 0..470. Varredura por `confiss`, `diari`, `diário` não retorna nenhum texto de diário/confessionário.
- **FATO** — único texto original ligado ao confessionário: ID **413** `"Falar com o Público"`. Ele é a ação do objeto **13363** `Confessionário` em `src/house_objects.c` (`{413}`) e dispara o estado `CONFESS` no FSM (`autonomy.c`, `case 413`).
- **FATO** — `[TALK]` tem 236 quadros/24 grupos e apenas mapeia grupos de fala; não contém prosa de diário.
- **FATO** — não há seção `[DIARY]`/`[CONFESSIONAL]` no DAT nem função/constante correspondente no decomp.
- **INFERÊNCIA registrada em PARIDADE.md** — `DIARY_CAPACITY=128`, `DIARY_TEXT_MAX=160`, validação `day>=0`/`hour in 0..23` (hora derivada de `(tempo/10+6)%24` e STRING 464), gatilho de gravação na ação 413 e formato textual de `diary_dump`.

### Implementado
- `src/diary.c` / `src/diary.h`: validação de `day`/`hour`, `diary_find_last(participant_id, day)` e comentários de inferência nas constantes.
- `src/confessional.c` / `src/confessional.h`: seleção apenas do texto original STRING 413 (`confessional_text_for_action`) e registro no diário sem inventar texto (`confessional_record`).
- `src/autonomy.c`: ao concluir a ação 413 (`CONFESS`), grava entrada no diário com STRING 413, dia, hora do relógio original e humor atual.
- `src/main.c`: inicializa/encerra o diário no ciclo de módulos.
- `src/selftest.c`: 13 asserts nomeados cobrindo init, add, validações, clamp, truncamento, contagens, busca, buffer circular, clear, shutdown, dump e integração da ação 413; texto de teste é placeholder.

### Bloqueado por falta de evidência (não inventado)
- Loader de prosa de confessionário: não existe texto além da STRING 413.
- Seleção contextual por `mood`/dia: sem tabela original; só há a ação 413.
- UI/tela do diário: sem título/layout/textos originais; nenhuma tela nova foi criada, portanto não há screenshot novo desta frente.
- Persistência em binário/save original: sem bloco de diário no decomp; mantido apenas `diary_dump` texto.