# Relatório de tradução — `FUN_0040eb30` @ `0040eb30`

## Nome provável
`InicializarAplicacaoJogo` / `InitGameApplication` (inferência), função de inicialização geral do jogo em `main.cpp`.

## Assinatura
```c
undefined4 FUN_0040eb30(void);
```
- Parâmetros: nenhum.
- Retorno: `1` em sucesso, `0` em falha.

## Comportamento geral
A função aloca e constrói uma sequência de subsistemas globais. Se qualquer alocação/construção falhar, a cadeia é interrompida e retorna `0`. Após todas as alocações, inicializa subsistemas centrais: objeto principal, modo de vídeo `640x480`, estado de jogo, entrada, som e mundo/mapa. Ao final, define flags globais e retorna `1`.

## Passo a passo
1. Aloca `0x15e6c` bytes e constrói `DAT_0044b9fc` via `FUN_0042d260`.
2. Se `DAT_0044b9fc == NULL`, falha.
3. Aloca `0x2806c` bytes e constrói `DAT_00448fb0` via `FUN_0042b6f0`.
4. Se `DAT_00448fb0 == NULL`, falha.
5. Aloca `0x340` bytes e constrói `DAT_004495c4` via `FUN_00437d30`.
6. Se `DAT_004495c4 == NULL`, falha.
7. Aloca `0x3a0` bytes e constrói `DAT_00449594` via `FUN_00437990`.
8. Se `DAT_00449594 == NULL`, falha.
9. Aloca `0x28` bytes e constrói `DAT_0044ba00` via `FUN_0042b5e0`.
10. Se `DAT_0044ba00 == NULL`, falha.
11. Aloca `0x40fb0` bytes e constrói `DAT_0044959c` via `FUN_00431630`.
12. Se `DAT_0044959c == NULL`, falha.
13. Aloca `0x142c` bytes e constrói `DAT_004495ac` via `FUN_00437860`.
14. Se `DAT_004495ac == NULL`, falha.
15. Aloca `8` bytes e constrói `DAT_004495c0` via `FUN_0042a040`.
16. Se `DAT_004495c0 == 0`, falha.
17. Aloca `0x2224` bytes e constrói `DAT_00449590` via `FUN_0042a210`.
18. Se `DAT_00449590 == NULL`, falha.
19. Aloca `0x14` bytes e constrói `DAT_004495b4` via `FUN_0042b0a0`.
20. Se `DAT_004495b4 == 0`, falha.
21. Aloca `0x306f4` bytes e constrói `DAT_004495b8` via `FUN_004251e0`.
22. Se `DAT_004495b8 == NULL`, falha.
23. Aloca `0x2001c` bytes e constrói `DAT_00449598` via `FUN_00422ac0`.
24. Se `DAT_00449598 == 0`, falha.
25. Aloca `0x4c` bytes e constrói `DAT_0044958c` via `FUN_004237a0`.
26. Se `DAT_0044958c == NULL`, falha.
27. Aloca `0x88` bytes e constrói `DAT_004495bc` via `FUN_00401000`.
28. Se `DAT_004495bc == NULL`, falha.
29. Aloca `0x2e8` bytes e constrói `DAT_00448fb4` via `FUN_00422420`.
30. Se `DAT_00448fb4 == NULL`, falha.
31. Aloca `0x1064` bytes e constrói `DAT_0044b9f8` via `FUN_00422360`.
32. Se `DAT_0044b9f8 == NULL`, falha.
33. Aloca `0x3c8` bytes e constrói `DAT_004495a4` via `FUN_0040a2d0`.
34. Se `DAT_004495a4 == NULL`, falha.
35. Aloca `0xa18` bytes e constrói `DAT_004495a0` via `FUN_0040ffb0`.
36. Se `DAT_004495a0 == 0`, falha.
37. Aloca `0x18` bytes e constrói `DAT_004495a8` via `FUN_00416a50`.
38. Se `DAT_004495a8 == 0`, falha.
39. Aloca `0x454` bytes e constrói `DAT_00449588` via `FUN_004365e0`.
40. Se `DAT_00449588 == NULL`, falha.
41. Aloca `0x38` bytes e constrói `DAT_004495b0` via `FUN_00403210`.
42. Se `DAT_004495b0 == NULL`, falha.
43. Aloca `0x10` bytes e constrói `DAT_004495cc` via `FUN_00421390`.
44. Se `DAT_004495cc == 0`, falha.
45. Aloca `0x104` bytes e constrói `DAT_004495c8` via `FUN_004216f0`.
46. Se `DAT_004495c8 == NULL`, falha.
47. Chama `FUN_0042d2b0(DAT_0044b9fc)`; se retornar `0`, falha.
48. Chama `FUN_0042d370(DAT_0044b9fc, 0x280, 0x1e0)`; valores correspondem a `640x480` (inferência); se retornar `0`, falha.
49. Chama `FUN_0042ece0(DAT_0044b9fc, 0, 0)`.
50. Chama `FUN_00403240(DAT_004495b0)`.
51. Chama `FUN_00437d70(DAT_004495c4, DAT_004491bc)`; `DAT_004491bc` provavelmente handle da janela (inferência); se retornar `0`, falha.
52. Chama `FUN_00437e40(DAT_004495c4, 0x140, 0xf0)`; valores correspondem a `320x240` (inferência).
53. Chama `FUN_004379c0(DAT_00449594)`; se retornar `0`, falha.
54. Chama `FUN_00437c40(DAT_00449594, 1, 0)`.
55. Chama `FUN_004316c0(DAT_0044959c)`; se retornar `0`, falha.
56. Define `DAT_004491e4 = 1`, `DAT_004491ec = 0`, `DAT_004491f0 = 0`.
57. Retorna `1`.

## Globais e estruturas relevantes
Alocador usado: `FUN_00429480(pool, tamanho, arquivo, linha)` com `DAT_00449350` como pool/heap (inferência).

| Global | Tamanho alocado | Construtor | Observação |
|---|---:|---|---|
| `DAT_0044b9fc` | `0x15e6c` | `FUN_0042d260` | Objeto principal / motor (inferência) |
| `DAT_00448fb0` | `0x2806c` | `FUN_0042b6f0` | Subsistema grande, possivelmente render/DirectDraw (inferência) |
| `DAT_004495c4` | `0x340` | `FUN_00437d30` | Entrada (inferência) |
| `DAT_00449594` | `0x3a0` | `FUN_00437990` | Som (inferência) |
| `DAT_0044ba00` | `0x28` | `FUN_0042b5e0` | Objeto pequeno (inferência) |
| `DAT_0044959c` | `0x40fb0` | `FUN_00431630` | Mundo/mapa (inferência) |
| `DAT_004495ac` | `0x142c` | `FUN_00437860` | Objeto médio (inferência) |
| `DAT_004495c0` | `8` | `FUN_0042a040` | Objeto mínimo (inferência) |
| `DAT_00449590` | `0x2224` | `FUN_0042a210` | Subsistema médio (inferência) |
| `DAT_004495b4` | `0x14` | `FUN_0042b0a0` | Objeto mínimo (inferência) |
| `DAT_004495b8` | `0x306f4` | `FUN_004251e0` | Subsistema grande (inferência) |
| `DAT_00449598` | `0x2001c` | `FUN_00422ac0` | Subsistema grande (inferência) |
| `DAT_0044958c` | `0x4c` | `FUN_004237a0` | Objeto pequeno (inferência) |
| `DAT_004495bc` | `0x88` | `FUN_00401000` | Objeto pequeno (inferência) |
| `DAT_00448fb4` | `0x2e8` | `FUN_00422420` | Objeto médio (inferência) |
| `DAT_0044b9f8` | `0x1064` | `FUN_00422360` | Objeto médio (inferência) |
| `DAT_004495a4` | `0x3c8` | `FUN_0040a2d0` | Objeto médio (inferência) |
| `DAT_004495a0` | `0xa18` | `FUN_0040ffb0` | Objeto médio (inferência) |
| `DAT_004495a8` | `0x18` | `FUN_00416a50` | Objeto mínimo (inferência) |
| `DAT_00449588` | `0x454` | `FUN_004365e0` | Objeto médio (inferência) |
| `DAT_004495b0` | `0x38` | `FUN_00403210` | Estado/modo de jogo (inferência) |
| `DAT_004495cc` | `0x10` | `FUN_00421390` | Objeto mínimo (inferência) |
| `DAT_004495c8` | `0x104` | `FUN_004216f0` | Objeto pequeno (inferência) |

Flags definidas no sucesso:
- `DAT_004491e4 = 1`
- `DAT_004491ec = 0`
- `DAT_004491f0 = 0`

Outras globais usadas:
- `DAT_004491bc`: passada para inicialização de entrada; provavelmente handle da janela (inferência).
- `DAT_00449350`: pool/heap usado pelo alocador (inferência).

## Chamadas importantes
- `FUN_00429480`: alocador com informação de arquivo/linha.
- Construtores: `FUN_0042d260`, `FUN_0042b6f0`, `FUN_00437d30`, `FUN_00437990`, `FUN_0042b5e0`, `FUN_00431630`, `FUN_00437860`, `FUN_0042a040`, `FUN_0042a210`, `FUN_0042b0a0`, `FUN_004251e0`, `FUN_00422ac0`, `FUN_004237a0`, `FUN_00401000`, `FUN_00422420`, `FUN_00422360`, `FUN_0040a2d0`, `FUN_0040ffb0`, `FUN_00416a50`, `FUN_004365e0`, `FUN_00403210`, `FUN_00421390`, `FUN_004216f0`.
- Inicializações: `FUN_0042d2b0`, `FUN_0042d370`, `FUN_0042ece0`, `FUN_00403240`, `FUN_00437d70`, `FUN_00437e40`, `FUN_004379c0`, `FUN_00437c40`, `FUN_004316c0`.

## Pseudocódigo limpo
```c
undefined4 InicializarAplicacaoJogo(void)
{
    void *mem;

    mem = Alloc(DAT_00449350, 0x15e6c, "main.cpp", 0xb3);
    DAT_0044b9fc = mem ? ConstructPrincipal(mem) : NULL;
    if (!DAT_0044b9fc) return 0;

    mem = Alloc(DAT_00449350, 0x2806c, "main.cpp", 0xb4);
    DAT_00448fb0 = mem ? ConstructRender(mem) : NULL;
    if (!DAT_00448fb0) return 0;

    mem = Alloc(DAT_00449350, 0x340, "main.cpp", 0xb5);
    DAT_004495c4 = mem ? ConstructInput(mem) : NULL;
    if (!DAT_004495c4) return 0;

    mem = Alloc(DAT_00449350, 0x3a0, "main.cpp", 0xb6);
    DAT_00449594 = mem ? ConstructSound(mem) : NULL;
    if (!DAT_00449594) return 0;

    mem = Alloc(DAT_00449350, 0x28, "main.cpp", 0xb7);
    DAT_0044ba00 = mem ? ConstructSmall0(mem) : NULL;
    if (!DAT_0044ba00) return 0;

    mem = Alloc(DAT_00449350, 0x40fb0, "main.cpp", 0xb8);
    DAT_0044959c = mem ? ConstructWorld(mem) : NULL;
    if (!DAT_0044959c) return 0;

    mem = Alloc(DAT_00449350, 0x142c, "main.cpp", 0xb9);
    DAT_004495ac = mem ? ConstructMedium0(mem) : NULL;
    if (!DAT_004495ac) return 0;

    mem = Alloc(DAT_00449350, 8, "main.cpp", 0xba);
    DAT_004495c0 = mem ? ConstructTiny0(mem) : 0;
    if (!DAT_004495c0) return 0;

    mem = Alloc(DAT_00449350, 0x2224, "main.cpp", 0xbb);
    DAT_00449590 = mem ? ConstructMedium1(mem) : NULL;
    if (!DAT_00449590) return 0;

    mem = Alloc(DAT_00449350, 0x14, "main.cpp", 0xbc);
    DAT_004495b4 = mem ? ConstructTiny1(mem) : 0;
    if (!DAT_004495b4) return 0;

    mem = Alloc(DAT_00449350, 0x306f4, "main.cpp", 0xbd);
    DAT_004495b8 = mem ? ConstructLarge0(mem) : NULL;
    if (!DAT_004495b8) return 0;

    mem = Alloc(DAT_00449350, 0x2001c, "main.cpp", 0xbe);
    DAT_00449598 = mem ? ConstructLarge1(mem) : 0;
    if (!DAT_00449598) return 0;

    mem = Alloc(DAT_00449350, 0x4c, "main.cpp", 0xbf);
    DAT_0044958c = mem ? ConstructSmall1(mem) : NULL;
    if (!DAT_0044958c) return 0;

    mem = Alloc(DAT_00449350, 0x88, "main.cpp", 0xc0);
    DAT_004495bc = mem ? ConstructSmall2(mem) : NULL;
    if (!DAT_004495bc) return 0;

    mem = Alloc(DAT_00449350, 0x2e8, "main.cpp", 0xc1);
    DAT_00448fb4 = mem ? ConstructMedium2(mem) : NULL;
    if (!DAT_00448fb4) return 0;

    mem = Alloc(DAT_00449350, 0x1064, "main.cpp", 0xc2);
    DAT_0044b9f8 = mem ? ConstructMedium3(mem) : NULL;
    if (!DAT_0044b9f8) return 0;

    mem = Alloc(DAT_00449350, 0x3c8, "main.cpp", 0xc3);
    DAT_004495a4 = mem ? ConstructMedium4(mem) : NULL;
    if (!DAT_004495a4) return 0;

    mem = Alloc(DAT_00449350, 0xa18, "main.cpp", 0xc4);
    DAT_004495a0 = mem ? ConstructMedium5(mem) : 0;
    if (!DAT_004495a0) return 0;

    mem = Alloc(DAT_00449350, 0x18, "main.cpp", 0xc5);
    DAT_004495a8 = mem ? ConstructTiny2(mem) : 0;
    if (!DAT_004495a8) return 0;

    mem = Alloc(DAT_00449350, 0x454, "main.cpp", 0xc6);
    DAT_00449588 = mem ? ConstructMedium6(mem) : NULL;
    if (!DAT_00449588) return 0;

    mem = Alloc(DAT_00449350, 0x38, "main.cpp", 199);
    DAT_004495b0 = mem ? ConstructGameState(mem) : NULL;
    if (!DAT_004495b0) return 0;

    mem = Alloc(DAT_00449350, 0x10, "main.cpp", 200);
    DAT_004495cc = mem ? ConstructTiny3(mem) : 0;
    if (!DAT_004495cc) return 0;

    mem = Alloc(DAT_00449350, 0x104, "main.cpp", 0xc9);
    DAT_004495c8 = mem ? ConstructSmall3(mem) : NULL;
    if (!DAT_004495c8) return 0;

    if (!InitPrincipal(DAT_0044b9fc)) return 0;
    if (!SetVideoMode(DAT_0044b9fc, 640, 480)) return 0;

    ClearOrReset(DAT_0044b9fc, 0, 0);
    InitGameState(DAT_004495b0);

    if (!InitInput(DAT_004495c4, DAT_004491bc)) return 0;
    SetInputArea(DAT_004495c4, 320, 240);

    if (!InitSound(DAT_00449594)) return 0;
    SetSoundOption(DAT_00449594, 1, 0);

    if (!InitWorld(DAT_0044959c)) return 0;

    DAT_004491e4 = 1;
    DAT_004491ec = 0;
    DAT_004491f0 = 0;

    return 1;
}
```