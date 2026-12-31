# Relatório de decompilação — `FUN_00414c80` @ `00414c80`

## Nome provável (inferência)

`RenderGameScreen` / `DrawMainGameView` — rotina de desenho da tela principal do jogo, usando DirectDraw/backbuffer, texto, sprites e lista de jogadores.

## Assinatura

```c
void __fastcall FUN_00414c80(void *view); // param_1 = objeto de view/janela (inferência)
```

## Visão geral

A função prepara o contexto gráfico, atualiza a view a partir do estado global do jogo, desenha vários blocos de UI (caixas/textos), desenha uma lista de até 12 entradas de jogadores com sprites de status/seleção, e finaliza desenhando uma região de seleção e um sprite final. Várias chamadas são protegidas por testes de visibilidade via `FUN_00412350`.

## Parâmetros

| Parâmetro | Tipo | Uso |
|---|---|---|
| `param_1` / `view` | `void *` | Objeto de view/janela; contém retângulos, índices e flags usados no desenho. |

## Globais e estruturas (offsets)

### Globais principais

| Símbodo | Uso inferido |
|---|---|
| `DAT_0044b9fc` | Backbuffer/superfície DirectDraw de destino. |
| `DAT_004491c0` | Paleta/contexto gráfico passado à preparação. |
| `DAT_004495c0` | Ponteiro para o estado principal do jogo. |
| `DAT_004495b4 + 0x10` | Nível de debug/validação; usado em checagens de assert/log. |
| `DAT_0044958c + 0x44` | Tabela de objetos de equipe/time. |
| `DAT_00449590 + 0x220c` | Tabela de entradas de jogadores, stride `0x3f` (63 bytes). |
| `DAT_00449588` | Objeto de seleção/região; usado por `FUN_00436cd0` e `FUN_00436b50`. |
| `DAT_00448fb0` | Contexto de fonte/texto. |
| `DAT_0044bc44` | Buffer de texto formatado. |
| `DAT_004491da`, `DAT_004491dc` | Flags/modos de exibição; `DAT_004491dc._2_2_` é a word alta. |
| `DAT_004491cc + índice` | Byte de flag por jogador/entrada. |

### Estado principal (`*DAT_004495c0`)

| Offset | Tipo | Uso |
|---|---|---|
| `+0x7c` | `int` | Passado para `FUN_00416770(view, ...)`. |
| `+0x88` | `int` | Sprite desenhado em um bloco condicional. |
| `+0x8c` | `int` | Sprite de destaque para jogador ativo/selecionado. |
| `+0x90` | `int` | Sprite alternativo quando há equipe secundária. |
| `+0x94` | `int` | Sprite desenhado quando flag por entrada é zero. |
| `+0xf0`, `+0xf2`, `+0xf4`, `+0xf6` | `short` | Retângulo 1: x, y, largura, altura. |
| `+0xf8`, `+0xfa`, `+0xfc`, `+0xfe` | `short` | Retângulo 2: x, y, largura, altura. |
| `+0x100`, `+0x102`, `+0x104`, `+0x106` | `short` | Retângulo 3: x, y, largura, altura. |
| `+0x108`, `+0x10a`, `+0x10c`, `+0x10e` | `short` | Retângulo 4: x, y, largura, altura. |
| `+0x110`, `+0x112`, `+0x114`, `+0x116` | `short` | Retângulo 5: x, y, largura, altura. |
| `+0x1a0`, `+0x1a2` | `short` | Usados como largura/altura em alguns testes de visibilidade. |

### Objeto de equipe (`*(... + 0x44) + índice`)

| Offset | Tipo | Uso |
|---|---|---|
| `+0x53c` | `int` | Sprite base da entrada de jogador. |
| `+0x544` | `int` | Sprite alternativo quando há equipe secundária. |

### Entrada de jogador (stride `0x3f`)

Base em `DAT_00449590 + 0x220c + offset`.

| Offset na entrada | Campo inferido |
|---|---|
| `+0x00` | Byte desconhecido. |
| `+0x01` | Byte de estado/tipo (`0`, `1` ou `2`); controla sprite extra. |
| `+0x02` | Flag de visibilidade; desenho ocorre quando é `0`. |
| `+0x17`..`+0x26` | Array de 4 `int` com handles/sprites (`aiStack_29`). |
| `+0x27` | `int` largura (`local_19`). |
| `+0x2b` | `int` altura (`local_15`). |
| `+0x2f` | `uint` x (`local_11`). |
| `+0x33` | `uint` y (`local_d`). |
| `+0x37` | `int` centro/posição auxiliar x (`local_9`). |
| `+0x3b` | `int` centro/posição auxiliar y (`local_5`). |

### Objeto `view` (`param_1`)

| Offset | Tipo | Uso |
|---|---|---|
| `+0x11c` | `uint` | Índice do jogador selecionado na lista. |
| `+0xa04` | `uint` | x do retângulo final. |
| `+0xa08` | `uint` | y do retângulo final. |
| `+0xa0c` | `int` | largura do retângulo final. |
| `+0xa10` | `int` | altura do retângulo final. |

## Passo a passo

1. Prepara o desenho: `FUN_0042d8c0(backbuffer, paleta)` e `FUN_0042e430(backbuffer, "__GRAPH__")`.
2. Atualiza a view com `FUN_00416770(view, state->+0x7c)` e `FUN_004167d0(view)`.
3. Desenha o primeiro bloco se o retângulo `+0xf0..+0xf6` for visível:
   - checagem de debug se nível `< 0x29`;
   - formata texto em `DAT_0044bc44` com `"<C 8> ..."` (inferência de formato);
   - obtém altura de fonte com `FUN_0042d140(font, 5, 3)`;
   - desenha texto centralizado horizontalmente e verticalmente no retângulo.
4. Desenha o segundo bloco conforme flags de modo:
   - se `DAT_004491da == (ushort)DAT_004491dc`, usa retângulo `+0xf8,+0xfa,+0x1a0,+0x1a2`;
   - caso contrário, só continua se a word alta de `DAT_004491dc` for zero, usando o mesmo retângulo;
   - checagem de debug com limiares `0x2b` ou `0x2a`;
   - formata `"<C 2> ..."` e desenha texto centralizado.
5. Desenha o terceiro bloco se o retângulo `+0x100,+0x102,+0x1a0,+0x1a2` for visível:
   - checagem de debug se nível `< 0x2c`;
   - formata `"<C 2> ..."` e desenha texto.
6. Desenha o quarto bloco:
   - se a