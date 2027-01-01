# Relatório: completar o painel de Opções do menu (port BBB 2002)

## 1. Diagnóstico do código atual

O menu já possui o estado `MENU_STATE_OPTIONS` e três itens em `options_menu_items`:

| Item | `string_id` | `action` | `y` | `enabled` |
|---|---:|---|---:|---|
| Duração do Dia | 338 | `MENU_ACTION_NONE` | 155 | true |
| Volume | 340 | `MENU_ACTION_NONE` | 202 | true |
| Voltar | 342 | `MENU_ACTION_BACK` | 249 | true |

Evidências do código:

- `menu_set_state(MENU_STATE_OPTIONS)` é usado a partir do item `Opções` do menu de pausa.
- `execute_item()` não faz nada para `MENU_ACTION_NONE`; portanto, hoje não existe ajuste de valor.
- `menu_handle_key()` só trata navegação vertical, confirmação e `ESC`.
- `menu_render()` não tem ramo dedicado para `MENU_STATE_OPTIONS`; ele cai no ramo genérico `else`, com título `"Menu"` e linhas em `226 + i*33`.
- A persistência visível no código é apenas `Save_Load("bbb_save.sav")` para continuar jogo; não há chamada de configuração no menu.

Conclusão: a estrutura de estado e navegação existe, mas falta o modelo de valores, a interação horizontal, a renderização específica e a integração com a configuração.

## 2. Objetivo

Completar o painel de Opções com quatro ajustes:

1. Duração/velocidade do dia.
2. Volume.
3. Som ligado/desligado.
4. Tela (janela/tela cheia, ou modo equivalente).

A proposta reutiliza:

- assets originais já usados pelo menu (`artwork_image`, `artwork_region`, `font_*`, `window_*`);
- navegação e hitboxes já existentes;
- persistência de configuração existente, quando disponível no repositório;
- testes de menu já previstos para o port.

## 3. Modelo de dados proposto

Manter `MenuItem` para rótulos e ações, e adicionar uma tabela paralela de descritores de opção. Isso evita alterar a estrutura base usada por todos os menus.

```c
typedef enum {
    OPTION_KIND_RANGE,
    OPTION_KIND_TOGGLE
} OptionKind;

typedef struct {
    int item_index;      /* índice em options_menu_items */
    OptionKind kind;
    int min_value;
    int max_value;
    int step;
} OptionDescriptor;
```

A tabela de opções ficaria com 4 descritores, mais o item `Voltar` sem descritor.

Funções esperadas da camada de configuração (nomes a confirmar no repositório; não inventar nomes finais):

```c
/* Leitura */
int config_get_day_duration(void);   /* ou velocidade, conforme motor */
int config_get_volume(void);
bool config_get_sound_enabled(void);
int config_get_screen_mode(void);

/* Escrita */
void config_set_day_duration(int value);
void config_set_volume(int value);
void config_set_sound_enabled(bool value);
void config_set_screen_mode(int value);

/* Persistência */
bool config_load(void);
bool config_save(void);
```

Observação: se o motor trabalha com velocidade e a UI mostra duração, a conversão deve ficar na camada de configuração, não no menu (inferência).

## 4. Layout com assets originais

### 4.1 Itens propostos

Reutilizar os três `y` já existentes e completar com os dois últimos espaçamentos usados no menu principal:

| Ordem | Opção | `y` proposto | Origem do `y` |
|---:|---|---:|---|
| 1 | Duração do Dia | 155 | existente |
| 2 | Volume | 202 | existente |
| 3 | Som | 249 | existente, hoje ocupado por Voltar |
| 4 | Tela | 296 | inferência, padrão do menu principal |
| 5 | Voltar | 343 | inferência, padrão do menu principal |

Assim, `options_menu_items` passaria a ter 5 itens. O item `Voltar` deve ser movido para o final.

### 4.2 Renderização

Criar um ramo dedicado:

```c
else if (g_menu.state == MENU_STATE_OPTIONS) {
    /* fundo já usado para estados não-main/info */
    artwork_image(1, 0, 0);
    centered("OPCOES", 97, 0xffff, 2); /* ou string original, se existir */

    for (i = 0; i < item_count; i++) {
        /* botão original 148x37 */
        button(row_text, 246, items[i].y - 4,
               i == selection, items[i].enabled);
    }
}
```

Cada botão pode exibir o valor no próprio texto, por exemplo:

- `Duracao do Dia: 120`
- `Volume: 80%`
- `Som: Ligado`
- `Tela: Janela`
- `Voltar`

Para indicar ajuste horizontal, o texto pode incluir setas:

```text
< Duracao do Dia: 120 >
```

Isso reutiliza `button()` e `artwork_region(11, ...)` sem criar novo asset (inferência de viabilidade; o texto precisa caber em 148 px com escala 2).

### 4.3 Título e rodapé

- Título: usar string original de opções, se existir; caso contrário, texto fixo `"OPCOES"` temporariamente (inferência).
- Rodapé: ampliar a dica para incluir `ESQUERDA/DIREITA: ajustar`.
- Manter o painel inferior `window_draw_rect(154, 416, 332, 44, 0x0846)`.

## 5. Strings originais

Já existem IDs para:

- 338: Duração do Dia
- 340: Volume
- 342: Voltar

Faltam IDs confirmados para:

- Som ligado/desligado
- Tela / modo de vídeo

Ação recomendada:

1. Procurar em `original_strings.h` por termos equivalentes: `Som`, `Audio`, `Tela`, `Video`, `Janela`, `Cheia`.
2. Se existirem, reutilizar os IDs encontrados.
3. Se não existirem, adicionar novos IDs sem colidir com a tabela existente (inferência de necessidade).

Não inventar IDs neste relatório.

## 6. Input proposto

### 6.1 Teclado

Manter o comportamento atual e adicionar, apenas em `MENU_STATE_OPTIONS`:

- `Esquerda`: decrementar valor da opção selecionada.
- `Direita`: incrementar valor da opção selecionada.
- `Enter`/`Espaco`:
  - para toggle: alternar valor;
  - para range: incrementar, equivalente a `Direita` (inferência de UX).
- `Esc`: voltar ao estado anterior.
- `Cima`/`Baixo`: navegação existente.

### 6.2 Mouse

Reutilizar hitboxes existentes. Para cada linha:

- `x` de 246 a 393;
- `y` de `item->y - 4` a `item->y + 32`;
- largura 148;
- altura 37.

Comportamento proposto:

- hover: selecionar linha;
- clique em `Voltar`: executar `MENU_ACTION_BACK`;
- clique em opção booleana: alternar;
- clique em opção numérica: incrementar; se o clique ocorrer na metade esquerda da linha, decrementar (inferência de UX).

### 6.3 Integração com `menu_handle_key`

Pseudo-fluxo:

```c
if (state == MENU_STATE_OPTIONS) {
    if (key == LEFT)  { adjust_selected(-1); return; }
    if (key == RIGHT) { adjust_selected(+1); return; }
}
/* comportamento atual */
```

`adjust_selected()` deve:

1. identificar o descritor da seleção atual;
2. ler valor atual da configuração;
3. aplicar `step`;
4. fazer clamp em `[min, max]`;
5. escrever na configuração;
6. marcar configuração como suja.

## 7. Persistência

### 7.1 Estratégia recomendada

- Carregar configuração em `menu_init()` ou garantir que já foi carregada pelo motor.
- Ao ajustar uma opção, atualizar a configuração em memória imediatamente.
- Marcar estado sujo.
- Persistir:
  - ao sair do painel com `Voltar`;
  - ao fechar o menu;
  - opcionalmente a cada alteração, se a API de save for barata (inferência).

### 7.2 Modo de tela

A alteração de tela pode exigir recriação da janela ou reinício (inferência). Duas opções:

1. Aplicar imediatamente se o motor expuser API de recriação de janela.
2. Salvar a preferência e informar que será aplicada no próximo início.

A escolha deve ser feita conforme a API existente do port; não inventar função de janela.

## 8. Testes propostos

### 8.1 Testes unitários de menu

1. `menu_init()` deixa o menu ativo no estado principal.
2. `move_selection()` pula itens desabilitados.
3. `MENU_STATE_OPTIONS` tem 5 itens após a alteração.
4. Seleção inicial é 0.
5. `MENU_ACTION_BACK` em opções retorna para `MENU_STATE_PAUSE` quando `prev_state == MENU_STATE_PAUSE`.
6. `MENU_ACTION_BACK` retorna para `MENU_STATE_MAIN` quando `prev_state == MENU_STATE_MAIN`.

### 8.2 Testes de ajuste

7. Volume não ultrapassa 0 nem 100.
8. Duração do dia não ultrapassa mínimo/máximo definidos pela configuração.
9. Som alterna entre ligado e desligado.
10. Tela alterna entre os modos válidos.
11. Ajuste em item não selecionado não altera valor.
12. `Voltar` não altera configuração.

### 8.3 Testes de persistência

13. Alterar volume, salvar e recarregar mantém o valor.
14. Alterar som, salvar e recarregar mantém o estado.
15. Alterar modo de tela, salvar e recarregar mantém o modo.
16. Falha de leitura não corrompe o menu; usar padrão seguro (inferência).

### 8.4 Testes de input e mouse

17. Seta esquerda/direita só ajusta em `MENU_STATE_OPTIONS`.
18. `Esc` em opções volta ao estado anterior.
19. Hover do mouse seleciona a linha correta.
20. Clique em `Voltar` executa back.
21. Clique em opção booleana alterna o valor.

### 8.5 Teste de renderização

22. `menu_render()` em `MENU_STATE_OPTIONS` não acessa ponteiro nulo.
23. Renderização com 5 itens não excede área útil antes do rodapé.
24. Snapshot visual opcional, se o projeto já tiver infraestrutura de golden tests (inferência).

## 9. Plano de implementação incremental

1. Localizar e documentar a API real de configuração e os IDs de string de Som/Tela.
2. Alterar `options_menu_items` para 5 itens, movendo `Voltar` para o final.
3. Adicionar descritores de opção e funções de leitura/escrita via configuração.
4. Implementar `adjust_selected()` com clamp.
5. Atualizar `menu_handle_key()` para esquerda/direita em opções.
6. Atualizar `menu_handle_mouse()` para hover/clique nas linhas.
7. Criar ramo dedicado em `menu_render()` para `MENU_STATE_OPTIONS`.
8. Integrar persistência ao sair do painel.
9. Adicionar testes unitários e de integração.
10. Validar visualmente com assets originais.

## 10. Riscos e pontos a confirmar

- Os IDs de string para `Som` e `Tela` não estão confirmados neste código (inferência de lacuna).
- A API real de configuração pode usar nomes diferentes dos exemplos (inferência).
- O modo de tela pode exigir reinício ou recriação de janela (inferência).
- O ramo genérico atual usa `226 + i*33`, enquanto os itens de opções usam `y` 155/202/249; a renderização dedicada deve resolver essa inconsistência.
- O texto com valor e setas precisa ser medido para não ultrapassar 148 px no botão original (inferência).

## 11. Critérios de aceite

- O painel de Opções exibe Duração do Dia, Volume, Som, Tela e Voltar.
- Cada opção pode ser ajustada por teclado.
- Os valores respeitam limites.
- O estado anterior é restaurado ao voltar.
- As alterações persistem após salvar e recarregar.
- Nenhum asset novo é necessário; apenas assets já usados pelo menu.
- Os testes de navegação, ajuste, persistência e mouse passam.