# Análise do subsistema de áudio `SoundEngine` (BBB 2002)

> Código analisado: funções em `004358d0`–`004365b?` (MixerThread truncado).  
> Observação: o módulo é um **motor de áudio DirectSound-like**, não a lógica principal de gameplay. A “lógica de jogo” aparece indiretamente como agendamento/disparo de vozes, prioridades e capacidade de canais.

---

## 1. Visão geral

O `SoundEngine` parece ser um gerenciador de vozes/buffers de áudio com:

- array de **slots de voz** (`this+0x08`, stride `0x18`);
- estrutura de **bancos/canais** (`this+0x0C`, entradas de `100` bytes);
- array de **recursos sonoros** (`this+0x10`, stride `0x28`);
- array de **buffers de mixagem** (`this+0x14`, stride `8`, até `8` entradas);
- thread de mixagem/agendamento (`SoundEngine_MixerThread`);
- recuperação de buffers perdidos a partir de arquivo (`SoundEngine_RecoverFromBufferLoss`);
- sincronização por `CriticalSection` e evento.

A implementação original usa chamadas de vtable compatíveis com DirectSound (`CreateSoundBuffer`, `Lock`, `Unlock`, `Restore`, `GetStatus`, `Stop`/release etc.). Isso é **inferência** baseada nos padrões de chamada.

---

## 2. Funções identificadas

| Endereço | Tamanho | Nome dado | Papel inferido |
|---|---:|---|---|
| `004358d0` | 200 | `SoundEngine_UpdateVoices` | Libera/encerra uma voz e limpa slot/banco associado. |
| `004359a0` | 453 | `SoundEngine_MixOrFlushBuffers` | Cria/aloca um buffer de mixagem em slot livre; faz `Lock` inicial se necessário. |
| `00435b70` | 74 | `SoundEngine_SmallHelper` | Limpa um slot de buffer: stop, reset, release de interfaces. |
| `00435bc0` | 189 | `SoundEngine_AdjustVoiceParams` | Ajusta parâmetros de voz; trata caso de buffer perdido/restaurado. |
| `00435c80` | 539 | `SoundEngine_RecoverFromBufferLoss` | Restaura buffers perdidos lendo dados de arquivo. |
| `00435ea0` | 1823 | `SoundEngine_MixerThread` | Thread de agendamento/mixagem: escolhe canal, prioridade, capacidade e dispara voz. |

---

## 3. Layout de campos observado

### 3.1 Objeto `SoundEngine` (`this`)

| Offset | Tipo inferido | Uso |
|---:|---|---|
| `+0x04` | ponteiro | Dispositivo DirectSound / factory de buffers. |
| `+0x08` | ponteiro | Array de slots de voz, stride `0x18`. |
| `+0x0C` | ponteiro | Array/banco de canais, entradas de `100` bytes. |
| `+0x10` | ponteiro | Array de recursos sonoros, stride `0x28`. |
| `+0x14` | ponteiro | Array de buffers de mixagem, stride `8`. |
| `+0x80` | buffer/path | Caminho/nome usado na recuperação de buffers. |
| `+0x188` | `int` | Quantidade de slots de voz. |
| `+0x18C` | `int` | Quantidade de entradas de banco/canal. |
| `+0x190` (`400`) | `int` | Quantidade de recursos sonoros. |
| `+0x350` | array | Fila/agenda de disparos, stride `0x18`. |
| `+0x4D4` | `int` | Índice atual na fila de disparos. |
| `+0x4D8` | `int` | Flag de trabalho pendente. |
| `+0x4E0` | `int` | Flag de término da thread. |
| `+0x4E8` | `HANDLE` | Evento de sincronização. |
| `+0x4EC` | `CRITICAL_SECTION` | Proteção da fila/estado. |

### 3.2 Slot de voz (`this+0x08`, stride `0x18`)

| Offset local | Nome inferido | Uso |
|---:|---|---|
| `+0x00` | `bufferOrBankPtr` | Ponteiro associado ao slot; comparado em buscas. |
| `+0x04` | `soundOrVoiceId` | ID do recurso/voz; `-1` indica vazio. |
| `+0x08` | `bankIndex` | Índice no banco/canal; `-1` indica sem banco. |

### 3.3 Recurso sonoro (`this+0x10`, stride `0x28`)

Campos observados:

| Offset | Uso |
|---:|---|
| `+0x0A` | Valor usado em capacidade (`<=` campo `+0x50` do banco). Possível campo compactado/short. |
| `+0x0E` | Tamanho/capacidade consumida (`iStack_2c`). |
| `+0x12` | Índice de banco associado ou `-1`. |
| `+0x16` / `+0x1A` | Timestamp 64-bit de fim/limite. |
| `+0x26` | Prioridade (byte). |

### 3.4 Entrada de banco/canal (`this+0x0C`, stride `100` bytes)

Campos observados:

| Offset | Uso |
|---:|---|
| `+0x00` | Ponteiro principal de buffer. |
| `+0x04` | Subestrutura/array de sub-buffers, stride `10` bytes. |
| `+0x50` | Quantidade/capacidade de sub-buffers. |
| `+0x54` | Capacidade restante / posição. |
| `+0x58` | ID de voz atual ou `-1`. |
| `+0x5C` / `+0x60` | Timestamp 64-bit. |

### 3.5 Fila de disparos (`this+0x350`, stride `0x18`)

| Offset local | Uso |
|---:|---|
| `+0x00` | ID de voz/slot (`iStack_1c`). |
| `+0x08` / `+0x0C` | Timestamp 64-bit de agendamento. |
| `+0x10` | Índice do recurso sonoro (`iVar8`). |

---

## 4. Análise por função

### 4.1 `SoundEngine_UpdateVoices(this, param_1)`

**Objetivo inferido:** encerrar uma voz associada ao slot `param_1`.

Fluxo:

1. Calcula slot em `this+0x08 + param_1*0x18`.
2. Lê `slot+4`; se for `-1`, não há voz ativa.
3. Se `slot+8 == -1`:
   - trata `slot+4` como índice em `this+0x10`;
   - chama método de vtable `+0x48` do recurso;
   - limpa `slot+4 = -1`, `slot+0 = 0`.
4. Caso contrário:
   - usa `slot+8` como índice de banco;
   - procura, no array de sub-buffers do banco, a entrada cujo primeiro campo seja igual a `slot+0`;
   - se encontrada, chama `+0x48` no objeto associado;
   - limpa `slot+4`, `slot+8`, `slot+0`;
   - zera campo `+4` da subentrada encontrada.

**Inferência:** `+0x48` é operação de stop/release de buffer/voz.

---

### 4.2 `SoundEngine_MixOrFlushBuffers(this, param_1, param_2, param_3, param_4)`

**Objetivo inferido:** criar um buffer de mixagem em um slot livre.

Fluxo:

1. Procura slot livre em `this+0x14` (stride `8`, máximo `8`).
2. Se todos ocupados, retorna `0`.
3. Calcula:
   - `uVar5 = (param_2 >> 3) * param_3`;
   - `local_3c = uVar5 * param_1`;
   - monta estrutura de descrição de buffer (`local_24`, tamanho `0x24`).
4. Chama `CreateSoundBuffer` via `this+0x04` (vtable `+0x0C`).
5. Se `param_1 != 0`:
   - faz `QueryInterface`-like para GUID em `0x004426a8`, armazenando em `this + slot*8 + 0x18`;
   - chama método `+0x0C` (provável `Lock`) do buffer secundário.
6. Em erro, registra via `FUN_00429e30` e retorna código.
7. Retorna `slotIndex + 1` em sucesso.

**Inferência:** `param_1` controla se haverá lock/mapeamento inicial do buffer.

---

### 4.3 `SoundEngine_SmallHelper(this, param_1)`

**Objetivo inferido:** limpar um slot de buffer.

Fluxo:

1. Se `this + param_1*8 + 0x0C` não for nulo:
   - chama `+0x48` (stop);
   - chama `+0x34(..., 0)` (reset);
   - se `this + param_1*8 + 0x10` não for nulo, chama `+0x08` (release);
   - chama `+0x08` no objeto principal.
2. Zera os dois ponteiros.

**Observação:** o offset base usado (`+0x0C`) pode indicar um array diferente do array de mixagem (`+0x14`). A relação exata é **inferência** e deve ser validada no código completo.

---

### 4.4 `SoundEngine_AdjustVoiceParams(this, param_1, ..., param_7)`

**Objetivo inferido:** aplicar parâmetros a uma voz/buffer.

Fluxo:

1. Obtém objeto em `this + param_1*8 + 0x0C`.
2. Chama método `+0x2C` com 7 parâmetros.
3. Se retornar código específico `-0x7787ff6a` (provável `DSERR_BUFFERLOST` ou equivalente):
   - chama `+0x50` (Restore);
   - repete `+0x2C` com parâmetros reorganizados.
4. Se erro, registra e retorna código.
5. Retorna `1` em sucesso.

**Inferência:** trata perda de buffer durante ajuste de parâmetros.

---

### 4.5 `SoundEngine_RecoverFromBufferLoss(param_1)` (`__fastcall`, `param_1 = this`)

**Objetivo inferido:** restaurar buffers perdidos a partir de arquivo.

Fluxo:

1. Abre arquivo em `param_1 + 0x80`.
2. Para cada recurso sonoro (`param_1 + 0x10`, stride `0x28`, quantidade `param_1 + 0x190`):
   - se objeto não nulo e `GetStatus` (vtable `+0x24`) tiver bit `2` (buffer lost):
     - chama `Restore` (`+0x50`);
     - chama `Lock` (`+0x2C`);
     - lê dados do arquivo para o buffer mapeado;
     - chama `Unlock` (`+0x4C`).
3. Para cada entrada de banco (`param_1 + 0x0C`, quantidade `param_1 + 0x18C`):
   - para cada sub-buffer (quantidade em `entry+0x50`):
     - verifica status; se perdido, restaura e marca flag.
   - se houve restauração e `entry+0x58 != -1`:
     - lock do buffer principal;
     - lê segmento do arquivo;
     - unlock.
4. Fecha arquivo.

**Inferência:** o arquivo em `+0x80` contém dados de áudio usados para recriar conteúdo de buffers perdidos.

---

### 4.6 `SoundEngine_MixerThread(param_1)` (truncado)

**Objetivo inferido:** thread de agendamento/mixagem.

Fluxo principal observado:

1. Loop até flag `+0x4E0`.
2. Se não há trabalho (`+0x4D8 == 0`), espera evento `+0x4E8`.
3. Entra na critical section `+0x4EC`.
4. Lê item da fila de disparos em `+0x350 + current*0x18`.
5. Calcula tempo decorrido usando `FUN_0042b660(DAT_0044ba00)` menos timestamp do item.
6. Se ainda dentro do limite temporal do recurso sonoro:
   - se recurso não tem banco associado (`+0x12 == -1`), procura melhor entrada de banco:
     - filtra por capacidade (`recurso+0x0E <= banco+0x54` e `recurso+0x0A <= banco+0x50`);
     - compara prioridade (`recurso+0x26` vs banco atual);
     - evita roubar voz ativa em slot de voz;
     - escolhe entrada com timestamp mais antigo entre capacidades iguais.
   - se encontrou entrada:
     - se entrada já ocupada, encerra voz antiga via `SoundEngine_UpdateVoices`;
     - associa nova voz à entrada;
     - decrementa capacidade do banco;
     - atualiza timestamp;
     - preenche slot de voz correspondente;
     - atualiza recurso sonoro com índice de banco.

O restante da função está truncado, mas o padrão indica **escalonamento de vozes por prioridade, capacidade e tempo**.

---

## 5. Lógica de áudio inferida

Embora não seja