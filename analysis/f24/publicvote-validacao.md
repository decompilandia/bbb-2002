# Auditoria de `src/publicvote.c` (BBB 2002)

## (A) Correções seguras implementáveis já

1. **Função:** `publicvote_run` — **linhas aprox. 62-71**  
   **Bug:** IDs de participantes são validados apenas como `>= 0`; não há limite aos 12 slots.  
   **Cenário que quebra:** `nominees = {0, 999}` é aceito; o estado global passa a conter ID fora do domínio e `publicvote_percent(999)` pode retornar porcentagem.  
   **Correção mínima:**
   ```c
   if (nominees[i] < 0 || nominees[i] >= 12) {
       return false;
   }
   ```

2. **Função:** `publicvote_run` — **linhas aprox. 53-59**  
   **Bug:** `g_initialized` é atribuído, mas nunca consultado; módulo pode executar após `publicvote_shutdown()` ou antes de `publicvote_init()`.  
   **Cenário que quebra:** chamada a `publicvote_shutdown()` seguida de `publicvote_run(...)` ainda retorna `true` e popula estado.  
   **Correção mínima:**
   ```c
   if (!g_initialized) {
       return false;
   }
   ```

3. **Funções:** `publicvote_count`, `publicvote_percent`, `publicvote_eliminated` — **linhas aprox. 193-223**  
   **Bug:** `g_count` não é validado antes de indexar `g_nominees[8]` e `g_percents[8]`.  
   **Cenário que quebra:** estado inválido/corrompido com `g_count = 9` causa leitura fora dos arrays.  
   **Correção mínima:**
   ```c
   if (g_count < 0 || g_count > 8) {
       return -1; /* em publicvote_count: return 0; */
   }
   ```

4. **Funções:** `publicvote_percent`, `publicvote_eliminated` — **linhas aprox. 198-223**  
   **Bug:** não consideram `g_initialized` ao acessar estado global.  
   **Cenário que quebra:** estado residual com `g_has_run == true` após shutdown pode ser consultado.  
   **Correção mínima:**
   ```c
   if (!g_initialized || !g_has_run) {
       return -1;
   }
   ```

5. **Função:** `publicvote_run` — **linhas aprox. 55-57**  
   **Bug:** `nominees == NULL` já é tratado; `weights == NULL` é tratado como pesos iguais. Não há correção segura adicional sem contrato.  
   **Cenário que quebra:** ponteiro `weights` não-NULL inválido não pode ser detectado em C.  
   **Correção mínima:** nenhuma possível apenas com validação de entrada; manter comportamento atual.

## (B) Hipóteses sem evidência

1. **Dia/hora:** não existem APIs de tempo neste arquivo; não há parâmetros de dia/hora em `publicvote_run`.  
   **Hipótese:** a validação temporal ocorre em outro módulo.  
   **Ação:** não alterar `publicvote.c` sem evidência do contrato.

2. **Indexação de IDs (0-based vs 1-based):** a correção de faixa `0..11` assume IDs baseados em zero.  
   **Hipótese:** o contrato do BBB pode usar IDs `1..12`.  
   **Ação:** parametrizar o limite ou confirmar o contrato antes de fixar a constante.

3. **`g_initialized` como pré-condição:** pode ser apenas estado informativo no original.  
   **Hipótese:** exigir init pode quebrar chamadores que usam o módulo sem inicialização explícita.  
   **Ação:** confirmar se `publicvote_init` é obrigatório antes de tornar a verificação fatal.

4. **`publicvote_eliminated` retorna maior porcentagem:** o nome sugere eliminado, mas em BBB a maior porcentagem pode ser justamente o eliminado.  
   **Hipótese:** não há evidência de que deveria retornar a menor porcentagem.  
   **Ação:** não inverter a comparação sem especificação.

5. **Soma exata de 100%:** o algoritmo de maior resto pode deixar `total != 100` após clamps em `base[0]`.  
   **Hipótese:** não está evidenciado que o original exigia soma exatamente 100 nem qual seria a correção.  
   **Ação:** não alterar a regra de distribuição sem spec.

6. **`weights == NULL`:** o código assume pesos iguais.  
   **Hipótese:** pode ser entrada inválida em vez de padrão.  
   **Ação:** confirmar contrato da API antes de rejeitar `NULL`.

7. **Thread-safety/reentrância:** estado global mutável.  
   **Hipótese:** não há evidência de requisito de concorrência no original.  
   **Ação:** não adicionar sincronização sem necessidade comprovada.

8. **Limpeza em falha de `publicvote_run`:** falhas de validação não limpam estado anterior.  
   **Hipótese:** pode ser comportamento intencional para preservar último resultado válido.  
   **Ação:** não alterar sem evidência.