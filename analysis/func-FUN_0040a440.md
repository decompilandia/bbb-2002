# Relatório de tradução — `FUN_0040a440` @ `0040a440`

## Nome provável (inferência)
`CInterface::Initialize` / `InitInterface` — função de inicialização do subsistema de interface/UI em `interf.cpp`, operando sobre o objeto apontado por `param_1` (`this`).

## Assinatura observada
```c
undefined4 __fastcall FUN_0040a440(int *param_1)
```
- `param_1`: ponteiro para estrutura/objeto de interface (`this`, inferência).
- Retorno: `1` em sucesso; `0` em falha de alocação.

## Visão geral
A função prepara o renderizador/paleta, inicializa/resetar o objeto de interface, aloca e constrói vários subobjetos (interface, painel, fonte/texto, controles e duas superfícies/objetos gráficos), configura retângulos com base em dimensões globais e ajusta atributos de uma tabela global de sprites/elementos.

## Passo a passo
1. Lê o ponteiro global de configuração `*DAT_004495c0` em `iVar2`.
2. Chama método virtual em `*DAT_00448fb4` no offset `+0x30`, passando três `short` de `iVar2` (`+0x258`, `+0x25a`, `+0x25c`).
3. Chama `FUN_0040a2f0((int)param_1)` — provável reset/inicialização base do objeto.
4. Salva o antigo `ExceptionList` em `param_1[0xe7]` (`offset 0x39c`) (inferência; comportamento preservado do decompilado).
5. Configura 15 entradas de paleta via `FUN_0042b8c0(DAT_00448fb0, índice, ...)`.
6. Se `param_1[0] == 0`:
   - aloca `0x148` bytes via `FUN_00429480(&DAT_00449350, ...)`;
   - constrói com `FUN_00409fc0`;
   - em falha retorna `0`.
   - chama `FUN_00409fd0(*param_1)`.
7. Se `param_1[1] == 0`:
   - aloca `0xbc0`;
   - constrói com `FUN_00406660`;
   - em falha retorna `0`.
   - chama `FUN_00406670(param_1[1])`.
8. Se `param_1[2] == 0`:
   - aloca `0x238`;
   - constrói com `FUN_00408ff0`;
   - em falha retorna `0`.
   - chama `FUN_00409000(param_1[2], 0x280, valor antigo de ExceptionList)`.
9. Se `param_1[3] == 0`:
   - aloca `0x34`;
   - constrói com `FUN_00406b00`;
   - em falha retorna `0`.
   - chama `FUN_00406b50(param_1[3])`.
10. Se `param_1[4] == 0`:
    - aloca e constrói `param_1[4]` com `FUN_004365e0` (tamanho `0x454`);
    - aloca e constrói `param_1[5]` com `FUN_004365e0` (tamanho `0x454`);
    - em falha retorna `0`.
11. Configura `param_1[4]`:
    - `iVar5 = (*DAT_00448fb4)->vtable[0x3c/4]()` (inferência de chamada virtual);
    - `FUN_00436670(param_1[4], iVar5, param_1[0xdf])`;
    - `*(param_1[4] + 0x44c) = (int)*(short)(*DAT_004495c0 + 0x3e6)`;
    - `FUN_00436a70(param_1[4], 0, 0, *(short)(*DAT_004495c0 + 0x25c) - 1, *(short)(*DAT_004495c0 + 0x25e) - 1)`.
12. Configura `param_1[5]`:
    - `iVar5 = (*DAT_00448fb4)->vtable[0x38/4]()` (inferência);
    - `FUN_00436670(param_1[5], iVar5, param_1[0xdf])`;
    - `*(param_1[5] + 0x44c) = (int)*(short)(*DAT_004495c0 + 0x3e6)`;
    - `FUN_00436a70(param_1[5], 0, 0, 0x27f, 0x1df - *(short)(*DAT_004495c0 + 0x25e))`.
13. Ajusta atributos globais via `FUN_0042adf0(DAT_00449590, índice, atributo, 0)`:
    - índices `0x25`, `0x26`, `0x27`: atributos `4` e `5`;
    - índices `0x47` a `0x51`: atributo `4`;
    - índices `0x52` a `0x58`: atributo `4`.
14. Restaura `ExceptionList` e retorna `1`.

## Globais e estruturas (offsets observados)
- `DAT_004495c0`: ponteiro para configuração global.
  - `+0x258`: `short` passado ao método virtual `+0x30`.
  - `+0x25a`: `short` passado ao método virtual `+0x30`.
  - `+0x25c`: `short` usado como largura (`-1`) e passado ao método virtual `+0x30`.
  - `+0x25e`: `short` usado como altura (`-1`) e em cálculo de retângulo.
  - `+0x3e6`: `short` copiado para `objeto+0x44c`.
- `DAT_00448fb4`: ponteiro para objeto com vtable.
  - vtable `+0x30`: método chamado com 3 `short`.
  - vtable `+0x38`: método sem argumentos explícitos no decompilado.
  - vtable `+0x3c`: método sem argumentos explícitos no decompilado.
- `DAT_00448fb0`: objeto de paleta; `FUN_0042b8c0` configura entradas.
- `DAT_00449350`: contexto/heap para `FUN_00429480` (alocador).
- `DAT_00449590`: tabela/objeto global manipulado por `FUN_0042adf0`.

### Campos de `param_1` (offsets em bytes)
- `param_1[0]` @ `+0x000`: subobjeto tamanho `0x148`.
- `param_1[1]` @ `+0x004`: subobjeto tamanho `0xbc0`.
- `param_1[2]` @ `+0x008`: subobjeto tamanho `0x238`.
- `param_1[3]` @ `+0x00c`: subobjeto tamanho `0x34`.
- `param_1[4]` @ `+0x010`: subobjeto tamanho `0x454`.
- `param_1[5]` @ `+0x014`: subobjeto tamanho `0x454`.
- `param_1[0xdf]` @ `+0x37c`: inteiro usado em `FUN_00436670`.
- `param_1[0xe7]` @ `+0x39c`: recebe valor antigo de `ExceptionList` (inferência/estranho no decompilado).

### Campo de subobjeto gráfico
- `objeto + 0x44c`: recebe `*(short)(*DAT_004495c0 + 0x3e6)`.

## Chamadas importantes
- `FUN_0040a2f0`: reset/inicialização base do objeto.
- `FUN_00429480`: alocação rastreada por arquivo/linha.
- `FUN_00409fc0`, `FUN_00409fd0`: construção/inicialização do subobjeto `0`.
- `FUN_00406660`, `FUN_00406670`: construção/inicialização do subobjeto `1`.
- `FUN_00408ff0`, `FUN_00409000`: construção/inicialização do subobjeto `2`.
- `FUN_00406b00`, `FUN_00406b50`: construção/inicialização do subobjeto `3`.
- `FUN_004365e0`, `FUN_00436670`, `FUN_00436a70`: construção/configuração dos subobjetos `4` e `5`.
- `FUN_0042b8c0`: configuração de paleta.
- `FUN_0042adf0`: ajuste de atributos da tabela global.

## Pseudocódigo limpo
```c
int __fastcall Interface_Initialize(Interface *this)
{
    Config *cfg = *g_pConfig;                 // DAT_004495c0
    void *oldExceptionList = ...;              // piStack_c

    g_pRenderer->Vtbl[0x30 / 4](cfg->short_258,
                                cfg->short_25a,
                                cfg->short_25c);

    ResetInterface(this);                     // FUN_0040a2f0
    this->field_39C = (int)oldExceptionList;  // inferência

    // Configuração de paleta
    for (int i = 0; i <= 14; ++i)
        g_pPalette->SetEntry(i, ...);          // FUN_0042b8c0

    if (!this->obj0) {
        this->obj0 = AllocAndConstruct(0x148, FUN_00409fc0);
        if (!this->obj0) return 0;
    }
    InitObj0(this->obj0);                     // FUN_00409fd0

    if (!this->obj1) {
        this->obj1 = AllocAndConstruct(0xBC0, FUN_00406660);
        if (!this->obj1) return 0;
    }
    InitObj1(this->obj1);                     // FUN_00406670

    if (!this->obj2) {
        this->obj2 = AllocAndConstruct(0x238, FUN_00408ff0);
        if (!this->obj2) return 0;
    }
    InitObj2(this->obj2, 0x280, oldExceptionList); // FUN_00409000

    if (!this->obj3) {
        this->obj3 = AllocAndConstruct(0x34, FUN_00406b00);
        if (!this->obj3) return 0;
    }
    InitObj3(this->obj3);                     // FUN_00406b50

    if (!this->obj4) {
        this->obj4 = AllocAndConstruct(0x454, FUN_004365e0);
        if (!this->obj4) return 0;

        this->obj5 = AllocAndConstruct(0x454, FUN_004365e0);
        if (!this->obj5) return 0;
    }

    int v4 = g_pRenderer->Vtbl[0x3C / 4]();
    ConfigureObj(this->obj4, v4, this->field_37C); // FUN_00436670
    this->obj4->field_44C = cfg->short_3E6;
    SetRect(this->obj4, 0, 0,
            cfg->short_25C - 1,
            cfg->short_25E - 1);              // FUN_00436a70

    int v5 = g_pRenderer->Vtbl[0x38 / 4]();
    ConfigureObj(this->obj5, v5, this->field_37C); // FUN_00436670
    this->obj5->field_44C = cfg->short_3E6;
    SetRect(this->obj5, 0, 0,
            0x27F,
            0x1DF - cfg->short_25E);          // FUN_00436a70

    for (int idx = 0x25; idx < 0x28; ++idx) {
        g_pTable->SetAttr(idx, 4, 0);         // FUN_0042adf0
        g_pTable->SetAttr(idx, 5, 0);
    }
    for (int idx = 0x47; idx < 0x52; ++idx)
        g_pTable->SetAttr(idx, 4, 0);
    for (int idx = 0x52; idx < 0x59; ++idx)
        g_pTable->SetAttr(idx, 4, 0);

    return 1;
}
```