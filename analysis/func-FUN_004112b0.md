# Relatório de tradução — `FUN_004112b0` @ `004112b0`

## Nome provável (inferência)

**Gerenciador/atualizador de rodada de prêmios** (`PrizeRound_Tick` / `AwardNextPrize`).  
A função parece controlar um ciclo de premiação: verifica temporizador, seleciona tipos de prêmio, atualiza contadores, desenha sprites/posições e finaliza a rodada quando não restam prêmios.

## Assinatura

```c
void __fastcall FUN_004112b0(void *param_1);
```

- `param_1`: ponteiro para uma estrutura/objeto de estado de premiação (inferência).
- Retorno: `void`.

## Condição de entrada

A função só executa o corpo principal se:

```c
*(int *)(param_1 + 0x170) != 0 && DAT_004491e0 == 0
```

Inferência: `+0x170` é um flag de ativação do sistema de prêmios; `DAT_004491e0 == 0` indica que não há uma premiação/vencedor global ativa no momento.

## Lógica geral

1. Calcula o tempo decorrido desde `param_1 + 0x120` usando `FUN_0042b660(DAT_0044ba00)`.
2. Compara o tempo decorrido com o limiar de 64 bits formado por:
   - parte alta: `param_1 + 0x12c`? Observação: no código o campo alto é `*(int *)(param_1 + 300)` (decimal), ou seja offset `0x12c`.
   - parte baixa: `param_1 + 0x128`.
3. Se o limiar foi atingido:
   - Se `param_1 + 0x174 != 0`: finaliza uma premiação em andamento.
   - Senão:
     - Se `param_1 + 0x164 == 0`: finaliza a rodada, escolhendo o tipo com maior contador.
     - Senão: seleciona o próximo tipo de prêmio válido, concede um prêmio e atualiza contadores.

## Campos da estrutura em `param_1`

| Offset | Tipo inferido | Uso |
|---|---:|---|
| `+0x120` | `int` (low 32 bits) | timestamp base, parte baixa |
| `+0x124` | `int` (high 32 bits) | timestamp base, parte alta |
| `+0x128` | `uint` | limiar de tempo, parte baixa |
| `+0x12c` (`300`) | `int` | limiar de tempo, parte alta |
| `+0x130` | base de array | base para contadores indexados por `1..12` |
| `+0x134` a `+0x160` | `int[12]` | contadores por tipo de prêmio, índices `1..12` |
| `+0x164` | `int` | quantidade de prêmios restantes na rodada |
| `+0x168` | `uint` | índice/tipo de prêmio atual, usado em seleção |
| `+0x16c` | `uint` | índice selecionado por `FUN_004116b0`, possivelmente jogador/alvo |
| `+0x170` | `int` | flag de ativação do sistema |
| `+0x174` | `int` | flag de premiação em andamento |

## Globais e tabelas relevantes

| Símbolo | Uso |
|---|---|
| `DAT_004491cd` | array de 12 bytes; indica tipos de prêmio habilitados (`!= '\0'`) |
| `DAT_004491da` | valor comparado ao tipo selecionado; provável tipo atual a evitar |
| `DAT_004491dc` | valor cuja parte baixa é comparada ao tipo selecionado |
| `DAT_004491e0` | global de estado/vencedor; `0` significa inativo; parte baixa usada como índice |
| `DAT_004491e2` | parte alta preservada ao montar `DAT_004491e0` |
| `DAT_00449590` | ponteiro para estado principal do jogo; `+0x220c` é base da tabela de registros de 63 bytes |
| `DAT_004495b0` | provável sistema de som |
| `DAT_004495c0` | ponteiro para estrutura de jogador/entidade; fornece coordenadas/posições |
| `DAT_0044ba00` | fonte de tempo usada por `FUN_0042b660` |

## Tabela de registros de 63 bytes

A função copia repetidamente 63 bytes (`0x3f`) de uma tabela para a variável local `local_40`:

```c
puVar5 = (undefined4 *)((indice + 5) * 0x3f + *(int *)(DAT_00449590 + 0x220c));
```

Ou seja, cada entrada tem 63 bytes e o índice efetivo é `indice + 5`.

Campos locais usados após a cópia (inferência de offsets dentro do registro de 63 bytes, a partir dos nomes/posições de stack):

| Variável local | Offset no registro | Uso na chamada |
|---|---:|---|
| `local_11` | `+0x2f` | argumento 1 de `FUN_00412290` |
| `local_d` | `+0x33` | argumento 2 |
| `local_19` | `+0x27` | argumento 3 |
| `local_15` | `+0x2b` | argumento 4 |

## Chamadas importantes

| Chamada | Papel inferido |
|---|---|
| `FUN_0042b660(DAT_0044ba00)` | obtém tempo atual de 64 bits |
| `FUN_00412290(param_1, x1, y1, x2, y2)` | desenha/blita algo usando a entidade e quatro valores do registro |
| `FUN_004116b0(param_1)` | seleciona um índice, possivelmente jogador/alvo |
| `FUN_0042adf0(DAT_00449590, 0x16, 3, 0)` | atualização/envio de estado ou pacote |
| `FUN_004035b0(DAT_004495b0, id, 100)` | toca som com volume 100 |

## Passo a passo detalhado

### 1. Finalização de premiação em andamento (`+0x174 != 0`)

Se houver um prêmio selecionado em `+0x16c`:

- copia o registro correspondente da tabela para `local_40`;
- chama `FUN_00412290(param_1, local_11, local_d, local_19, local_15)`.

Depois, independentemente de `+0x16c`:

- obtém a entidade em `*DAT_004495c0`;
- chama `FUN_00412290` com posições `+0x118/+0x11a` até `+0x11c/+0x11e`;
- limpa `+0x174`;
- reinicia o temporizador com limiar `1.000.000`;
- retorna.

### 2. Finalização da rodada (`+0x164 == 0`)

- Procura, entre os 12 contadores em `+0x134..+0x160`, o maior valor.
- Armazena em `DAT_004491e0` o índice do maior contador, preservando a parte alta de `DAT_004491e2`.
- Chama `FUN_0042adf0(DAT_00449590, 0x16, 3, 0)`.
- Desenha:
  - registro fixo no offset `0x56a` da tabela;
  - posições da entidade `*DAT_004495c0`: `+0xf8/+0xfa` até `+0x1a0/+0x1a2`;
  - posições da entidade: `+0x100/+0x102` até `+0x1a0/+0x1a2`;
  - registro correspondente a `+0x168`;
  - registro correspondente ao vencedor `(DAT_004491e0 & 0xffff)`;
  - posições da entidade: `+0x118/+0x11a` até `+0x11c/+0x11e`.
- Toca som `0x23` com volume `100`.
- Retorna.

### 3. Concessão de um prêmio (`+0x164 != 0`)

- Avança `+0x168` ciclicamente de `1` a `12`.
- Pula tipos desabilitados segundo `DAT_004491cd`.
- Evita tipos iguais a `DAT_004491da` ou à parte baixa de `DAT_004491dc`.
- Reinicia o temporizador com limiar `10.000.000`.
- Marca `+0x174 = 1`.
- Chama `FUN_004116b0(param_1)` e armazena o resultado em `+0x16c`.
- Incrementa o contador do tipo selecionado em `+0x130 + (+0x16c * 4)`.
- Decrementa `+0x164`.
- Desenha o registro correspondente a `+0x16c`.
- Desenha posições da entidade `*DAT_004495c0`: `+0x118/+0x11a` até `+0x11c/+0x11e`.
- Toca som `0x17` com volume `100`.

## Pseudocódigo limpo

```c
void __fastcall PrizeRound_Tick(void *p)
{
    if (*(int *)((char *)p + 0x170) == 0) return;
    if (DAT_004491e0 != 0) return;

    longlong now = FUN_0042b660(DAT_0044ba00);
    longlong elapsed = now - *(longlong *)((char *)p + 0x120);
    int elapsedHi = (int)((unsigned long long)elapsed >> 32);

    if (*(int *)((char *)p + 0x12c) > elapsedHi) return;
    if (*(int *)((char *)p + 0x12c) == elapsedHi &&
        *(unsigned int *)((char *)p + 0x128) >= (unsigned int)elapsed) return;

    /* Finaliza premiação em andamento */
    if (*(int *)((char *)p + 0x174) != 0) {
        if (*(int *)((char *)p + 0x16c) != 0) {
            CopyRecord63(p, *(int *)((char *)p + 0x16c));
            FUN_00412290(p, local_11, local_d, local_19, local_15);
        }

        void *ent = *DAT_004495c0;
        FUN_00412290(p,
            (int)*(short *)((char *)ent + 0x118),
            (int)*(short *)((char *)ent + 0x11a),
            (int)*(short *)((char *)ent + 0x11c),
            (int)*(short *)((char *)ent + 0x11e));

        *(int *)((char *)p + 0x174) = 0;

        longlong t = FUN_0042b660(DAT_0044ba00);
        *(int *)((char *)p + 0x120) = (int)t;
        *(unsigned int *)((char *)p + 0x128) = 1000000;
        *(int *)((char *)p + 0x124) = (int)((unsigned long long)t >> 32);
        *(int *)((char *)p + 0x12c) = 0;
        return;
    }

    /* Finaliza rodada quando não restam prêmios */
    if (*(int *)((char *)p + 0x164) == 0) {
        int bestValue = 0;
        int bestIndex = 1;
        int *counter = (int *)((char *)p + 0x134);

        for (int i = 1; i < 0x0d; i++) {
            if (bestValue < *counter) {
                DAT_004491e0 = (DAT_004491e2 << 16) | (unsigned short)i;
                bestValue = *counter;
            }
            counter++;
        }

        FUN_0042adf0(DAT_00449590, 0x16, 3, 0);

        CopyRecord63FromTableOffset(0x56a);
        FUN_00412290(p, local_11, local_d, local_19, local_15);

        void *ent = *DAT_004495c0;
        FUN_00412290(p,
            (int)*(short *)((char *)ent + 0xf8),
            (int)*(short *)((char *)ent + 0xfa),
            (int)*(short *)((char *)ent + 0x1a0),
            (int)*(short *)((char *)ent + 0x1a2));
        FUN_00412290(p,
            (int)*(short *)((char *)ent + 0x100),
            (int)*(short *)((char *)ent + 0x102),
            (int)*(short *)((char *)ent + 0x1a0),
            (int)*(short *)((char *)ent + 0x1a2));

        CopyRecord63(p, *(int *)((char *)p + 0x168));
        FUN_00412290(p, local_11, local_d, local_19, local_15);

        CopyRecord63(p, DAT_004491e0 & 0xffff);
        FUN_00412290(p, local_11, local_d, local_19, local_15);

        FUN_00412290(p,
            (int)*(short *)((char *)ent + 0x118),
            (int)*(short *)((char *)ent + 0x11a),
            (int)*(short *)((char *)ent + 0x11c),
            (int)*(short *)((char *)ent + 0x11e));

        FUN_004035b0(DAT_004495b0, 0x23, 100);
        return;
    }

    /* Seleciona próximo tipo de prêmio válido */
    unsigned int selectedType;
    do {
        do {
            int idx = *(int *)((char *)p + 0x168) % 0x0c;
            selectedType = idx + 1;
            *(unsigned int *)((char *)p + 0x168) = selectedType;
        } while (DAT_004491cd[idx] == '\0');
    } while (DAT_004491da == selectedType ||
             (DAT_004491dc & 0xffff) == selectedType);

    longlong t = FUN_0042b660(DAT_0044ba00);
    *(int *)((char *)p + 0x120) = (int)t;
    *(unsigned int *)((char *)p + 0x128) = 10000000;
    *(int *)((char *)p + 0x124) = (int)((unsigned long long)t >> 32);
    *(int *)((char *)p + 0x12c) = 0;
    *(int *)((char *)p + 0x174) = 1;

    unsigned int sel = FUN_004116b0((int)p);
    *(unsigned int *)((char *)p + 0x16c) = sel;
    *(int *)((char *)p + sel * 4 + 0x130) += 1;
    *(int *)((char *)p + 0x164) -= 1;

    CopyRecord63(p, sel);
    FUN_00412290(p, local_11, local_d, local_19, local_15);

    void *ent = *DAT_004495c0;
    FUN_00412290(p,
        (int)*(short *)((char *)ent + 0x118),
        (int)*(short *)((char *)ent + 0x11a),
        (int)*(short *)((char *)ent + 0x11c),
        (int)*(short *)((char *)ent + 0x11e));

    FUN_004035b0(DAT_004495b0, 0x17, 100);
}
```

Observação: `CopyRecord63(...)` representa a cópia de 63 bytes da tabela para `local_40`, seguida do uso dos campos locais; foi abstraída para manter o pseudocódigo legível. Os offsets e valores numéricos acima são os presentes no código decompilado; nomes funcionais são inferências.