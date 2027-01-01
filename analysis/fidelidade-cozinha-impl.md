# Plano de Implementação — Cozinha / Inventário / Mercado (BBB 2002)

Base: tabela de strings IDs 0–470. Inferências marcadas. Nenhum offset/nome de função inventado.

## 1. Escopo e premissas

- **[FATO]** Sistema de alimentação documentado por strings (§1 da análise).
- **[FATO]** Inventário e mercado **não** têm evidência direta na tabela; tratados como **módulos opcionais/pendentes** até confirmação nas lacunas 224–299, 313–327, 417–449.
- **[INFERÊNCIA]** Implementar primeiro cozinha (comprovada), depois inventário/mercado como extensões condicionais.

## 2. Módulo Cozinha (comprovado)

### 2.1 Ações (IDs)
- `Cozinhar` (408)
- `Comer` (412)
- `Roubar Comida` (414)
- `Varrer Cozinha` (403) — local varredível (padrão 402–406)

### 2.2 Regra literal (ID 362)
> "Quando estiver com fome, você pode comer o que tiver na mesa ou então preparar algo no fogão para você e os demais moradores da casa comerem."

Implementar:
- Gatilho: fome (medidor de Alimentação baixo).
- Fonte A: mesa (comida pronta).
- Fonte B: fogão (preparar).
- Alcance: compartilhado (todos os moradores).

### 2.3 Estados da mesa (IDs 466–468)
- 466: `%sJá tem comida preparada na mesa`
- 467: `%sComida preparada por %s`
- 468: `%sSem comida`

**[INFERÊNCIA]** Modelo: um slot compartilhado (booleano + autor), não lista de porções. Bloquear/avisar preparo se já houver comida (prefixo "Já").

### 2.4 Medidor (IDs 361, 462, 378)
- Rótulo: `Nível de Alimentação:` (361)
- HUD: `Nível de Alimentação: %d` (462) → inteiro
- Aviso: `Seu Nível de Alimentação está muito baixo para %s` (378)

**[INFERÊNCIA]** `%s` final = nome da ação tentada; bloqueio ou aviso por nível insuficiente (não comprovado se bloqueia).

### 2.5 Integração com outros medidores
- `Varrer Cozinha` (403) alimenta Aceitação (356: "Varrer a casa ... aumentam Nível de Aceitação").
- **[INFERÊNCIA]** Cozinha = local de Aceitação, não de Alimentação.

## 3. Módulo Inventário (não comprovado)

- **[FATO]** Nenhuma string de item/posse/bolsa na tabela.
- Único indício: 465 `%s%s está usando` → objetos utilizáveis existem, mas nomes ausentes.
- **[INFERÊNCIA]** Nomes podem estar nas lacunas 224–299, 313–327, 417–449.

**Plano:** não implementar inventário persistente agora; apenas hook genérico de "usar objeto" (465) se necessário.

## 4. Módulo Mercado (não comprovado)

- **[FATO]** Nenhuma string de loja/compra/preço/moeda.
- Únicas vias de comida: mesa, fogão, roubo (414).
- **[INFERÊNCIA]** Economia monetária ausente; "mercado" informal.

**Plano:** não implementar mercado; manter apenas `Roubar Comida` (414) como via de subtração.

## 5. Números provados (usar apenas estes)

| Dado | ID | Valor/Formato |
|------|----|---------------|
| Medidor Alimentação | 462 | `%d` (inteiro) |
| Relógio | 464 | `%02d:%02d` (MM:SS) |
| Duração do dia (unidade) | 339 | `min` |
| Idade (unidade) | 6 | `anos` |
| Votos | 62 | `votos` |
| Atributos participante | 8–15 | 8 (Carisma, Humor, Comunicativo, Caráter, Preparo Físico, Libido, Higiene, Emocional) |
| Personalidades | 90–101 | 12 |
| Bolas | 102–113 | 12 |
| Peças nomeadas | 114–125 | 12 |
| Cartas genéricas | 126–137 | 12 |
| Trios de dados | 138–149 | 12 |
| Balões | 150–161 | 12 |
| Peças xadrez genéricas | 162–173 | 12 |
| Baús | 174–185 | 12 |
| Conchas | 186–197 | 12 |
| Naipes/valores | 202–213 | 12 (Ás…Dama) |
| Dias da semana | 301–307 | 7 |
| Tipos de dia especial | 343–347 | 5 |
| Prompts de escolha | 80–88 | 9 |
| Avisos nível baixo | 375–379 | 5 |
| Locais varridos | 402–406 | 5 |

**[FATO]** Nenhum número de balanceamento (decaimento, porções, limiares) aparece na tabela. **[INFERÊNCIA]** São constantes no código/dados, não recuperáveis desta lista.

## 6. Regras numéricas da Prova do Líder (IDs 214–219)
- Dados: trio (84, 138–149), critério soma, resultados menor/maior (214, 215).
- Balão: coroa (216); Baú: coroa (218); Concha: pérola (219); Rei (217).
- **[FATO]** Sem pontuação máxima/limite nas strings.

## 7. Lacunas e riscos
- Lacunas: 17–19, 28–29, 35–39, 44–49, 55–59, 65–69, 74–79, 89, 224–299, 313–327, 373, 417–449.
- **[INFERÊNCIA]** Ausência ≠ inexistência; inventário/mercado podem estar lá.

## 8. Ordem de implementação sugerida
1. Cozinha: ações 408/412/414 + regra 362 + estados 466–468 + medidor 462/378.
2. Integração Aceitação via `Varrer Cozinha` (403 + 356).
3. Hook genérico de uso (465) para objetos.
4. Inventário/mercado: aguardar confirmação nas lacunas; não implementar sem evidência.

## 9. Advertência
Nenhum offset, endereço, nome de função ou constante numérica foi inferido de bytes. Tudo baseado em IDs/textos. Inferências marcadas.

## 10. Implementação entregue (Frente 6)

Base: STRINGS 0–470 (`extracted/strings.txt` / `src/original_strings.h`).
Nenhum texto, número ou constante de balanceamento novo foi inventado.

### 10.1 Cozinha / mesa (implementado)
- **STRING 466** `%sJá tem comida preparada na mesa`: bloqueia um segundo
  preparo enquanto houver comida na mesa.
- **STRING 467** `%sComida preparada por %s`: estado "comida presente",
  com o nome do autor vindo de `game_get_state()->participants[id].name`.
- **STRING 468** `%sSem comida`: estado vazio.
- **STRING 362** regra literal: com fome, comer da mesa ou preparar no
  fogão. `autonomy_order(id, 0)` escolhe `408 Cozinhar` quando a mesa está
  vazia e `412 Comer` quando há comida.
- **STRING 408 / 412 / 414**: `Cozinhar` preenche o slot compartilhado;
  `Comer` e `Roubar Comida` consomem o slot e aplicam
  `needs_apply_eat` (recuperação de Alimentação depois da caminhada).
- **STRING 403**: `Varrer Cozinha` usa o mesmo caminho de limpeza (estado
  `SWEEPING`, Aceitação sobe, conforme **356**).
- **STRING 378** `Seu Nível de Alimentação está muito baixo para %s`:
  `autonomy_object` aplica a validação existente `low_need`; `412/414`
  ficam isentos do piso de fome (são a via de recuperar Alimentação).
- **STRING 361 / 462** `Nível de Alimentação: %d`: formato inteiro
  original preservado; nenhum limiar novo foi criado.
- **Inferência marcada:** capacidade de **um** preparo por vez e consumo
  do slot por `Comer`/`Roubar Comida` derivam de 466–468 (não há `%d` de
  porções nas strings). O `%s` inicial de 466–468 foi preenchido com
  string vazia para não inventar prefixo/cor.

### 10.2 Inventário / Mercado (removidos)
- Nenhuma string 0–470 contém item, posse, bolsa, loja, compra, preço ou
  moeda (`analysis/fidelidade-cozinha.md` §2–§3).
- `src/shop.c`/`src/shop.h` (rodada 40) continham 6 itens, preços e
  "estalecas" sem evidência: eram **invenção**. Arquivos e teste
  correspondente foram removidos; a única via de subtração de comida é
  **414 `Roubar Comida`**, agora operando sobre o slot da mesa.

### 10.3 Arquivos e verificação
- `src/simulation.c/.h`: `table_food` (-1 vazio ou autor), API
  `simulation_table_food/cook_table/eat_table/steal_table/table_message/
  busy_message`; persistido no bloco de save (tamanho novo já validado).
- `src/autonomy.c`: validação 466/468/378 em `autonomy_object`,
  preenchimento/consumo no `object_effect`, 403 em `SWEEPING`.
- `src/selftest.c`: seção 17b cobre textos 361/362/378/403/408/412/414/462,
  estados 466–468, bloqueios, cozinha/comer/roubo/varredura; 102/102 PASS.
- Build: `make` com `-Wall -Wextra` sem avisos; `./bbb --selftest` verde.