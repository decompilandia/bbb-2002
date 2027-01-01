# Auditoria de `src/house_objects.c` — BBB 2002

## (A) Correções seguras implementáveis já

| # | Função / Objeto | Linha aprox. | Cenário que quebra | Correção mínima (C) |
|---|-----------------|--------------|---------------------|----------------------|
| 1 | `house_objects` (array global) | 5–22 | **Tamanho variável do campo `strings`**: inicializadores têm 1 a 6 IDs (ex.: "Vassoura" tem 6). Se `HouseObject.strings` no header for array fixo `< 6`, ocorre *overflow* silencioso; se `> 6`, lixo nos slots extras. (inferência: struct não visível aqui) | No header, definir `int strings[6];` (máximo observado) e, no `.c`, completar com `0` os slots não usados (ex.: `{412,408,0,0,0,0}`). Em C89/C90, inicialização parcial já zera o resto — **garantir que o header declare `[6]`**. |
| 2 | `house_objects[11]` e `[12]` | 15–16 | **ID de mapa duplicado `13344`** para dois "Banco" distintos. Se o renderer/engine usa `id` como chave única (ex.: `props[id]`), o segundo sobrescreve o primeiro. | Atribuir IDs únicos (ex.: `13344` e `13345`) ou, se o engine aceita múltiplos objetos no mesmo anchor, documentar no header que `id` não é chave única. |
| 3 | `house_objects[16]` e `[17]` | 21–22 | **ID `-1` (sentinela) usado como coordenada de mapa**. Se consumidor faz `map[id]` ou `id >= 0` como válido, ocorre acesso inválido (negativo → wrap em unsigned ou índice -1). | Mudar para `0` (se 0 = "sem anchor") ou constante `MAP_ID_NONE = 0xFFFF` e ajustar consumidor para testar `id != MAP_ID_NONE`. **Não remover entradas** — só corrigir valor. |
| 4 | `house_objects_count` | 24 | **Contagem 18 > "12 slots" do menu/sistema** (conforme prompt). Se outro módulo aloca `HouseObject slots[12]` e copia `house_objects_count` itens, *buffer overflow*. | **Neste arquivo**: adicionar `static_assert` (C11) ou `#define HOUSE_OBJECTS_MAX 12` + `#error` se `house_objects_count > HOUSE_OBJECTS_MAX`. Como é C89/90, usar `#if house_objects_count > 12 #error "Excede 12 slots" #endif` no header consumidor. |
| 5 | Inicializadores de `strings` | 5–22 | **Ausência de terminador/sentinela** nos arrays de IDs de string. Consumidor que itera até `0` funciona (C zera o resto), mas consumidor que usa contagem fixa (ex.: `for(i=0;i<2;i++)`) lê lixo/zero em entradas com 1 ID. | Padronizar: sempre terminar com `0` explícito nos inicializadores (ex.: `{400,0}`) e documentar no header que lista é terminada em `0`. |

## (B) Hipóteses sem evidência direta no arquivo

| # | Hipótese | Por que não há evidência aqui |
|---|----------|-------------------------------|
| 1 | Consumidor assume máx. 2 strings por objeto (maioria tem 1–2). | "Vassoura" (6) e "Banheiro" (3) fogem do padrão, mas o arquivo não mostra código de leitura. |
| 2 | Engine exige `id > 0` para todos os props. | Só vemos `-1` em duas entradas; não há validação visível. |
| 3 | Sistema de menu usa índice 0–11 fixo (12 slots) e ignora `house_objects_count`. | Contagem 18 existe, mas não há loop de menu neste `.c`. |
| 4 | Coordenadas `x,y` fora dos limites do mapa (ex.: 457, 359). | Não há definição de `MAP_W/MAP_H` neste arquivo. |
| 5 | Strings 399–416 existem na tabela de strings global. | Comentário diz que sim, mas não há `#include "strings.h"` nem verificação. |
| 6 | Entradas duplicadas "Piscina" (índice 13 e 17) causam lógica dupla. | Mesmo nome e strings, IDs de mapa diferentes (`13359` vs `-1`); intenção desconhecida. |