## (A) Correções seguras implementáveis já

1. **`party_add_guest`** (linhas ~96–114): valida apenas `participant_id < 0`; aceita IDs `>= 12`, fora dos 12 slots.  
   Cenário que quebra: `party_add_guest(12)` retorna `true`, incrementa `s_guest_count` e depois `party_has_guest(12)` retorna `true`.  
   Correção mínima:
   ```c
   if (participant_id < 0 || participant_id >= 12) {
       return false;
   }
   ```

2. **`party_has_guest`** (linhas ~123–133): mesma omissão de limite superior para `participant_id`.  
   Cenário que quebra: consulta por ID fora dos slots pode ser tratada como participante válido se estiver na lista.  
   Correção mínima:
   ```c
   if (!s_initialized || !s_active || participant_id < 0 || participant_id >= 12) {
       return false;
   }
   ```

3. **`party_fun_bonus`** (linhas ~135–148): mesma omissão de limite superior para `participant_id`.  
   Cenário que quebra: ID fora dos 12 slots pode receber bônus `1.0f` se tiver sido adicionado como convidado.  
   Correção mínima:
   ```c
   if (participant_id < 0 || participant_id >= 12) {
       return 0.0f;
   }
   ```

Observação: assumindo que IDs de participante são índices de slot `0..11`, conforme o domínio de 12 slots. Não há dereferência de ponteiro NULL no código; `party_theme_name` retorna `NULL` por contrato, sem strings de tema.

## (B) Hipóteses sem evidência

1. **`party_start`** (linhas ~41–57): `day` e `theme` têm apenas limite inferior (`< 0`). Se o domínio define máximo de dias/temas, falta validação superior, mas não há constante ou evidência no arquivo.  
   Hipótese: rejeitar `day`/`theme` acima do máximo válido do jogo.

2. **`party_start`** (linhas ~41–57): pode ser chamada com festa já ativa e reinicia estado sem `party_end` explícito. Pode ser estado inválido, mas a semântica original não está evidenciada.  
   Hipótese: exigir `!s_active` antes de iniciar nova festa.

3. **`party_init`** (linhas ~16–27): se já inicializado, retorna `true` sem resetar estado. Pode ser comportamento esperado ou bug, sem evidência.  
   Hipótese: redefinir estado ao reinicializar.

4. **`party_theme_name`** (linhas ~90–94): retorna `NULL` incondicionalmente. Comentários indicam ausência de strings de tema, então provavelmente é intencional; se houver contrato de nome não nulo, faltaria tabela de temas.  
   Hipótese: validar `theme` e retornar nome apenas para tema válido.

5. **Overflow**: não foi identificado caminho concreto de overflow; `s_guest_count` é guardado por `MAX_GUESTS` e não há aritmética com `day`, `theme` ou `participant_id`.  
   Hipótese: nenhum overflow reproduzível com o código atual.

6. **`MAX_GUESTS 16` vs. 12 slots**: capacidade de convidados maior que o número de participantes distintos possíveis. Não causa overflow, mas pode ser inconsistência de domínio.  
   Hipótese: `MAX_GUESTS` deveria ser 12 se convidados forem apenas participantes.