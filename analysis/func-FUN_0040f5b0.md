# Relatório de `FUN_0040f5b0` @ `0x0040f5b0`

## Nome provável
`CarregarRecursosDaZona` / `InicializarNivelGrafico` (**inferência**), pois carrega seções `GRAPH LOAD`, `GRAPH`, `FONT`, `CONST`, `HOTSPOT`, `STRINGS`, `TALK`, `MOVE`, `TERRAIN` e `CREDITS_INFO`, além de criar uma superfície `640x480`.

## Assinatura
```c
undefined4 FUN_0040f5b0(void);
```
- Parâmetros: nenhum.
- Retorno: `0` em falha, `1` em sucesso (**inferência**: código de sucesso/erro).

## Visão geral
A função inicializa/carrega um conjunto de recursos gráficos e de dados associados a uma zona/nível. Ela usa um caminho base em `DAT_004490b8`, abre seções nomeadas, cria superfície, carrega fonte, constantes, hotspots, strings, diálogos, movimento, terreno e créditos. Também calcula tabelas/máscaras de cor a partir do formato de pixel do dispositivo gráfico.

## Passo a passo
1. Tenta abrir/processar a seção `GRAPH LOAD` usando `DAT_0044b9fc` e `DAT_004490b8`; se falhar, retorna `0`.
2. Processa a seção `GRAPH LOAD`.
3. Se o campo `short` em `DAT_0044b9fc + 0x15e6a` for diferente de `-1`:
   - marca esse campo como `-1`;
   - se o inteiro em `+0x15c54` for não nulo, calcula uma máscara de cor 16 bits a partir dos campos `+0x15c58`, `+0x15c5c`, `+0x15c60` e `+0x15c64`;
   - grava a máscara em `_DAT_0044eab4` e deriva constantes de conversão de cor em `_DAT_0044ea70`, `_DAT_0044ea74`, `_DAT_0044ea78`, `_DAT_0044ea80`, `_DAT_0044ea84`, `_DAT_0044ea8c` e `_DAT_0044eab0`.
4. Chama configurações gráficas: `FUN_0042e9a0(..., 0xf81f)`, `FUN_0042d8c0(..., 0)` e `FUN_0042f020(..., 0,0,0,0)`.
5. Tenta abrir/processar a seção `GRAPH`; se falhar, retorna `0`.
6. Processa a seção `GRAPH`.
7. Cria/obtém uma superfície/recurso com `FUN_0042d6e0(DAT_0044b9fc, 0x280, 0x1e0, 1, -1)` e salva em `DAT_004491c0`; se nulo, retorna `0`.
8. Carrega fonte com `FUN_0042b730(DAT_00448fb0, 0x4490b8, "FONT")`; se falhar, retorna `0`.
9. Configura objeto `DAT_004495c4` com `FUN_00437e40(..., 0x140, 0xf0)`.
10. Configura objeto `DAT_00449594` com `FUN_00437c40(..., 1, 0)`.
11. Carrega constantes com `FUN_0042a050(DAT_004495c0, 0x4490b8, "CONST")`; se falhar, retorna `0`.
12. Carrega hotspots com `FUN_0042a260(DAT_00449590, 0x4490b8, "HOTSPOT")`; se falhar, retorna `0`.
13. Carrega strings com `FUN_0042b0c0(DAT_004495b4, 0x4490b8, "STRINGS")`; se falhar, retorna `0`.
14. Carrega talk/diálogos com `FUN_004213a0(DAT_004495cc, 0x4490b8, "TALK")`; se falhar, retorna `0`.
15. Preenche `local_18c` com parâmetros:
   - `[0] = 7`
   - `[1] = 0x400`
   - `[2] = 0x40`
   - `[3] = 0x200`
   - `[4] = 0x100`
16. Inicializa movimento com `FUN_00425270(DAT_004495b8, 1, 0x400, 0x200, 0xc00, 0x4490b8, "MOVE")`; se falhar, retorna `0`.
17. Chama `FUN_004237c0(DAT_0044958c, local_18c)`; se falhar, retorna `0`.
18. Chama `FUN_00404890()`.
19. Copia a string global `DAT_004490b8` para `local_18c + 5`, ou seja, para o buffer de caminho dentro da estrutura local.
20. Define `DAT_0044b7f0 = DAT_00448fb4`.
21. Copia as strings literais `"TERRAIN"`, `"GRAPH"` e `"GRAPH"` para buffers locais de 32 bytes (`local_78`, `local_58`, `local_38`). Esses buffers não aparecem em chamadas visíveis no trecho (**inferência**: código morto, preparação não usada ou otimização).
22. Preenche variáveis locais:
   - `local_18 = 0x280`
   - `local_14 = 0x1e0`
   - `local_10 = 0x80`
   - `local_c = *(int*)(*DAT_004495c0 + 0x260)`
   - `local_8 = 6`
   - `local_4 = 0x200`
23. Chama o método virtual no offset `+0x24` de `DAT_00448fb4`, passando `local_18c + 5`; se retornar `0`, retorna `0`.
24. Define `DAT_004491e4 = 3`.
25. Escreve `1` nos 2 bytes baixos de `DAT_004491dc`.
26. Chama `FUN_00416a60(DAT_004495a8, (int)(local_18c + 4), "CREDITS_INFO")`.
27. Chama `FUN_00403750(DAT_004495b0, 0)`.
28. Chama `FUN_0042e210(DAT_0044b9fc, "GRAPH LOAD")`.
29. Retorna `1`.

## Globais e estruturas

### Objeto gráfico `DAT_0044b9fc`
- `+0x15c54`: `int*`/flag não nulo usado para decidir cálculo da máscara de cor.
- `+0x15c58`: inteiro usado como shift de um canal de cor.
- `+0x15c5c`: inteiro usado como shift de um canal de cor.
- `+0x15c60`: inteiro usado como shift de um canal de cor.
- `+0x15c64`: inteiro comparado com `6`; altera largura do primeiro canal (`0x3f` vs `0x1f`).
- `+0x15e6a`: `short`; comparado com `-1`; depois definido como `-1` (**inferência**: flag de tabelas de cor já inicializadas).

### Globais de cor derivadas
- `_DAT_0044eab4`: máscara de cor 16 bits.
- `_DAT_0044ea70`, `_DAT_0044ea74`, `_DAT_0044ea78`, `_DAT_0044ea80`, `_DAT_0044ea84`, `_DAT_0044ea8c`, `_DAT_0044eab0`: constantes derivadas da máscara.
- `DAT_0044fac0`, `DAT_0044fab8`, `DAT_0044fabc`: máscaras auxiliares usadas nos deslocamentos.

### Outros globais
- `DAT_004490b8`: buffer/caminho base usado pelos carregadores.
- `DAT_00448fb0`: objeto gerenciador de fonte (**inferência**).
- `DAT_00448fb4`: objeto com vtable; método `+0x24` recebe o caminho; também copiado para `DAT_0044b7f0`.
- `DAT_004491c0`: resultado da criação/obtenção da superfície `640x480`.
- `DAT_004491e4`: definido como `3`.
- `DAT_004491dc`: apenas os 2 bytes baixos são definidos como `1`.
- `DAT_004495c0`: objeto de constantes; `*DAT_004495c0 + 0x260` fornece um inteiro.
- `DAT_004495c4`: objeto configurado com `0x140 x 0xf0`.
- `DAT_00449594`: objeto configurado com `FUN_00437c40(..., 1, 0)`.
- `DAT_00449590`: hotspots.
- `DAT_004495b4`: strings.
- `DAT_004495cc`: talk/diálogos.
- `DAT_004495b8`: movimento.
- `DAT_0044958c`: objeto que recebe `local_18c`.
- `DAT_004495a8`: créditos.
- `DAT_004495b0`: objeto resetado com `FUN_00403750(..., 0)`.

### Estrutura local `local_18c[69]`
- `[0] = 7`
- `[1] = 0x400`
- `[2] = 0x40`
- `[3] = 0x200`
- `[4] = 0x100`
- `[5...]`: buffer de 256 bytes para caminho (**inferência**: 69 `uint` = 276 bytes; deslocamento 5 = 20 bytes; restante = 256 bytes).

### Buffers locais de 32 bytes
- `local_78`: recebe `"TERRAIN"`.
- `local_58`: recebe `"GRAPH"`.
- `local_38`: recebe `"GRAPH"`.

## Chamadas importantes
| Chamada | Papel provável |
|---|---|
| `FUN_0042dc10` | Abrir seção de configuração/recurso |
| `FUN_0042e430` | Processar seção aberta |
| `FUN_0042e9a0`, `FUN_0042d8c0`, `FUN_0042f020` | Configuração gráfica |
| `FUN_0042d6e0` | Criar/obter superfície `640x480` |
| `FUN_0042b730` | Carregar fonte |
| `FUN_00437e40`, `FUN_00437c40` | Configurar objetos auxiliares |
| `FUN_0042a050` | Carregar constantes |
| `FUN_0042a260` | Carregar hotspots |
| `FUN_0042b0c0` | Carregar strings |
| `FUN_004213a0` | Carregar talk/diálogos |
| `FUN_00425270` | Inicializar movimento |
| `FUN_004237c0` | Registrar parâmetros em objeto de movimento |
| `FUN_00404890` | Rotina auxiliar não detalhada |
| `vtable +0x24` de `DAT_00448fb4` | Carregar/inicializar terreno usando caminho |
| `FUN_00416a60` | Carregar créditos |
| `FUN_00403750` | Resetar objeto |
| `FUN_0042e210` | Fechar/liberar seção `GRAPH LOAD` |

## Pseudocódigo limpo
```c
undefined4 FUN_0040f5b0(void)
{
    uint local_18c[69];
    char local_78[32], local_58[32], local_38[32];
    int local_18, local_14, local_10, local_c, local_8, local_4;

    if (!FUN_0042dc10(g_graphics, g_basePath, "GRAPH LOAD"))
        return 0;

    FUN_0042e430(g_graphics, "GRAPH LOAD");

    if (*(short *)(g_graphics + 0x15e6a) != -1) {
        *(short *)(g_graphics + 0x15e6a) = -1;
        if (*(int *)(g_graphics + 0x15c54) != 0) {
            uint mask;
            if (*(int *)(g_graphics + 0x15c64) == 6)
                mask = 0x3f << ((byte)*(int *)(g_graphics + 0x15c5c) & 0x1f);
            else
                mask = 0x1f << ((byte)*(int *)(g_graphics + 0x15c5c) & 0x1f);

            mask |= 0x1f << ((byte)*(int *)(g_graphics + 0x15c60) & 0x1f);
            mask |= 0x1f << ((byte)*(int *)(g_graphics + 0x15c58) & 0x1f);

            g_colorMask = mask & 0xffff;
            /* derivações de cor omitidas: ver offsets _DAT_0044ea* */
        }
    }

    FUN_0042e9a0(g_graphics, 0xf81f);
    FUN_0042d8c0(g_graphics, 0);
    FUN_0042f020(g_graphics, 0, 0, 0, 0);

    if (!FUN_0042dc10(g_graphics, g_basePath, "GRAPH"))
        return 0;

    FUN_0042e430(g_graphics, "GRAPH");

    g_surface640x480 = FUN_0042d6e0(g_graphics, 0x280, 0x1e0, 1, -1);
    if (g_surface640x480 == 0)
        return 0;

    if (!FUN_0042b730(g_fontManager, g_basePathAddress, "FONT"))
        return 0;

    FUN_00437e40(g_obj_004495c4, 0x140, 0xf0);
    FUN_00437c40(g_obj_00449594, 1, 0);

    if (!FUN_0042a050(g_constManager, g_basePathAddress, "CONST"))
        return 0;
    if (!FUN_0042a260(g_hotspotManager, g_basePathAddress, "HOTSPOT"))
        return 0;
    if (!FUN_0042b0c0(g_stringManager, g_basePathAddress, "STRINGS"))
        return 0;
    if (!FUN_004213a0(g_talkManager, g_basePathAddress, "TALK"))
        return 0;

    local_18c[0] = 7;
    local_18c[1] = 0x400;
    local_18c[2] = 0x40;
    local_18c[3] = 0x200;
    local_18c[4] = 0x100;

    if (!FUN_00425270(g_moveManager, 1, 0x400, 0x200, 0xc00, g_basePathAddress, "MOVE"))
        return 0;
    if (!FUN_004237c0(g_moveState, local_18c))
        return 0;

    FUN_00404890();

    /* copia g_basePath para local_18c[5..] */
    strcpy_to_uint_buffer((char *)(local_18c + 5), g_basePath);

    g_terrainOrLevelGlobal = g_terrainOrLevelObject;

    /* buffers locais preenchidos, mas não usados no trecho visível */
    copy_string(local_78, "TERRAIN");
    copy_string(local_58, "GRAPH");
    copy_string(local_38, "GRAPH");

    local_18 = 0x280;
    local_14 = 0x1e0;
    local_10 = 0x80;
    local_c = *(int *)(*(int *)g_constManager + 0x260);
    local_8 = 6;
    local_4 = 0x200;

    if (!g_terrainOrLevelObject->LoadOrInit((char *)(local_18c + 5)))
        return 0;

    g_state_004491e4 = 3;
    *(unsigned short *)g_state_004491dc = 1;

    FUN_00416a60(g_creditsManager, (int)(local_18c + 4), "CREDITS_INFO");
    FUN_00403750(g_obj_004495b0, 0);
    FUN_0042e210(g_graphics, "GRAPH LOAD");

    return 1;
}
```

## Observações
- Nomes de funções e objetos são inferências baseadas em strings e padrão de uso.
- `DAT_004490b8` é tratado como caminho base, mas seu conteúdo exato não é visível neste trecho.
- Os buffers `local_78`, `local_58` e `local_38` são preenchidos e não usados nas chamadas visíveis; isso pode ser código morto ou preparação para trecho não mostrado (**inferência**).