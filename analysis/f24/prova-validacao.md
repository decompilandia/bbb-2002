# Auditoria de `src/prova.c`

## (A) Correções seguras implementáveis já

1. **Função `prova_compute`, ~linhas 64–67** — dereferência de `game->participants[i]` sem validar `game->participants` quando `game->participant_count > 0`.  
   **Cenário que quebra:** `GameState` parcial/corrompido com `participant_count > 0` e `participants == NULL` causa SIGSEGV.  
   **Correção mínima:**
   ```c
   if (game != NULL && game->participant_count > 0 && game->participants == NULL) {
       game = NULL;
   }
   ```

2. **Função `prova_compute`, ~linhas 96–99** — overflow signed no cálculo de `score` por casts `(int)` e multiplicações.  
   **Cenário que quebra:** `stamina`, `social` ou `days_in_game` grandes, ou valores unsigned acima de `INT_MAX`, geram UB e podem escolher vencedor errado.  
   **Correção mínima:**
   ```c
   long long score = (long long)e->stamina * 3LL +
                     (long long)e->social * 2LL +
                     (long long)e->days_in_game * 4LL +
                     (long long)(e->random_roll % 101U);
   if (score > INT_MAX) score = INT_MAX;
   e->score = (int)score;
   if (ctx->mode == PROVA_MODE_PLAYABLE && game != NULL &&
       e->participant_id == game->active_participant_id) {
       if (e->score <= INT_MAX - 15) e->score += 15;
       else e->score = INT_MAX;
   }
   ```

3. **Função `prova_compute`, ~linha 65** — dependência de `GAME_MAX_PARTICIPANTS` ser igual à capacidade real de `ctx->entries`.  
   **Cenário que quebra:** constante maior que o array real escreve fora dos slots de `entries`.  
   **Correção mínima:**
   ```c
   for (int i = 0; i < game->participant_count &&
                   ctx->participant_count < GAME_MAX_PARTICIPANTS &&
                   ctx->participant_count < (int)(sizeof(ctx->entries) / sizeof(ctx->entries[0]));
        i++) {
   ```

4. **Função `prova_compute`, ~linha 75** — `p->name` é usado como string C sem garantir terminador nulo.  
   **Cenário que quebra:** `name` sem `'\0'` dentro do buffer causa leitura fora do campo.  
   **Correção mínima:**
   ```c
   if (memchr(p->name, '\0', sizeof(p->name)) == NULL) {
       snprintf(e->name, sizeof(e->name), "%s", "participante");
   } else {
       snprintf(e->name, sizeof(e->name), "%s", p->name[0] ? p->name : "participante");
   }
   ```

5. **Função `prova_log_append`, ~linha 19** — `PROVA_LOG_SIZE - 1` pode underflow se `PROVA_LOG_SIZE == 0`.  
   **Cenário que quebra:** configuração com tamanho 0 transforma o limite em valor enorme e permite escrita fora do buffer.  
   **Correção mínima:**
   ```c
   if (ctx == NULL || fmt == NULL || PROVA_LOG_SIZE == 0 ||
       ctx->log_len >= PROVA_LOG_SIZE - 1) {
       return;
   }
   ```

6. **Função `prova_write_log`, final do arquivo** — não verifica `fputs` nem `fclose`.  
   **Cenário que quebra:** falha de escrita/fechamento retorna `true` com log parcial.  
   **Correção mínima:**
   ```c
   if (fputs(g_prova.log, file) == EOF) {
       fclose(file);
       return false;
   }
   return fclose(file) == 0;
   ```

7. **Funções de consulta (`prova_get_winner`, `prova_get_winner_name`, `prova_get_context`, `prova_finish`)** — uso antes de `prova_init` expõe estado zeroado, inclusive `winner_id == 0` em vez de `-1`.  
   **Cenário que quebra:** chamada antes da inicialização retorna vencedor inválido.  
   **Correção mínima, consistente com `prova_run_ex`:**
   ```c
   if (!g_initialized) {
       prova_init();
   }
   ```

## (B) Hipóteses sem evidência

1. **Estados de participante diferentes de `PARTICIPANT_STATE_ELIMINATED`** — o código inclui qualquer estado não eliminado. Não há evidência de que estados inválidos devam ser excluídos; pode ser regra intencional.

2. **`ProvaMode` fora do enum** — valores inválidos são tratados como simulado. Não há evidência de que o original deva rejeitar ou normalizar de outra forma.

3. **`game->participant_count` negativo ou maior que a capacidade real de `game->participants`** — o loop não dereferencia se for negativo, mas a capacidade real do array não é conhecida neste arquivo. Validar limite exigiria contrato do `GameState`, não evidenciado aqui.

4. **IDs de participante fora de 0..11** — em `prova.c` os IDs não são usados como índice de array; apenas comparados e armazenados. Não há evidência de que este módulo deva rejeitar IDs fora dos 12 slots.

5. **Faixas válidas de `days_in_game`, `stamina` e `social`** — não há limites definidos neste arquivo. Limitar valores mudaria a regra de pontuação válida.

6. **`game_get_state()` retornando `NULL`** — o código já trata como “sem participantes”. Não há evidência de que isso seja impossível no original.

7. **Thread-safety/reentrância** — o módulo usa estado global. Não há evidência sobre requisito de concorrência no original.