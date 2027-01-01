# Auditoria de `src/confessional.c` (BBB 2002)

## (A) Correções Seguras Implementáveis Já

### 1. Ausência de validação de `participant_id` (índice de 12 slots)
- **Função**: `confessional_record`
- **Linha aprox.**: 14 (chamada `diary_add`)
- **Cenário que quebra**: `participant_id < 0` ou `>= 12` causa acesso fora dos limites em `diary_add` (buffer overflow / corrupção de memória).
- **Correção mínima**:
```c
bool confessional_record(int participant_id, int day, int hour, int mood)
{
    if (participant_id < 0 || participant_id >= 12) return false; /* (inferência: 12 slots) */
    const char *text = confessional_text_for_action(CONFESSIONAL_STRING_ID);
    if (text == NULL || text[0] == '\0')
        return false;
    return diary_add(participant_id, day, hour, mood, text);
}
```

### 2. Ausência de validação de `day` e `hour`
- **Função**: `confessional_record`
- **Linha aprox.**: 14
- **Cenário que quebra**: Valores negativos ou excessivamente grandes (`day < 0`, `hour < 0 || hour >= 24`) propagam para `diary_add`, podendo estourar arrays internos de diário.
- **Correção mínima**:
```c
    if (participant_id < 0 || participant_id >= 12) return false;
    if (day < 0) return false;                 /* (inferência: dia não-negativo) */
    if (hour < 0 || hour >= 24) return false;  /* (inferência: hora 0-23) */
```

### 3. Ausência de validação de `mood`
- **Função**: `confessional_record`
- **Linha aprox.**: 14
- **Cenário que quebra**: `mood` fora do domínio esperado por `diary_add` (ex.: enum limitado) causa estado inválido ou índice fora de range em tabelas internas.
- **Correção mínima**:
```c
    if (mood < 0 || mood >= MOOD_MAX) return false; /* (inferência: MOOD_MAX definido em diary.h) */
```

### 4. `confessional_text_for_action` retorna `NULL` para `action_id` inválido, mas chamador não valida `action_id` antes de chamar
- **Função**: `confessional_record`
- **Linha aprox.**: 12
- **Cenário que quebra**: Se `CONFESSIONAL_STRING_ID` for alterado acidentalmente para valor inválido, `text == NULL` e função retorna `false` silenciosamente (comportamento seguro atual, mas frágil).
- **Correção mínima**: Manter verificação de `text == NULL` (já existe). Nenhuma mudança necessária além das validações acima.

---

## (B) Hipóteses Sem Evidência Direta no Arquivo

1. **`diary_add` pode não validar `text` quanto a comprimento máximo** — risco de overflow no buffer de string do diário.  
   *Evidência*: Não visível em `confessional.c`; depende de `diary.c`.

2. **`menu_get_string` pode retornar ponteiro para buffer estático sobrescrito** — uso posterior de `text` após outra chamada de menu corromperia conteúdo.  
   *Evidência*: Não visível aqui; depende de `menu.c`.

3. **Concorrência / reentrância** — se `confessional_record` for chamado de múltiplas threads ou ISRs, estado global de `menu`/`diary` pode corromper.  
   *Evidência*: Arquivo não mostra locks ou variáveis thread-local.

4. **`CONFESSIONAL_STRING_ID` fora do range de `menu_get_string`** — se a constante for maior que o número de strings do menu, `menu_get_string` pode ler fora de array.  
   *Evidência*: Constante definida em header não fornecido.

5. **Validação de `day` contra calendário do jogo** (ex.: dia > total de dias da edição).  
   *Evidência*: Regra de negócio não presente no código exibido.