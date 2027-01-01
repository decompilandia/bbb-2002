# Relatório — Frente 17 (módulo de strings embutido)

## 1. API pública visível / inferida

A partir do trecho fornecido, a estrutura visível é apenas a tabela estática:

```c
static const struct { int id; const char *text; } STRING_TABLE[];
```

Os símbolos públicos exatos **não aparecem no trecho**; portanto, os nomes abaixo são **inferência** e devem ser confirmados no módulo embutido:

- `const char *string_get(int id)` — retorno do texto por ID.
- `int string_count(void)` ou equivalente — quantidade de entradas.
- `int string_has(int id)` — existência opcional de ID.

Recomendação: manter os IDs numéricos originais da `STRING_TABLE` como contrato público, sem remapear.

## 2. Onde ligar no jogo real

Inferência de posicionamento por semântica dos textos (nenhuma evidência de referência em `src/` foi fornecida):

| Arquivo provável | Função/fluxo provável | IDs / grupos |
|---|---|---|
| `menu.c` | menu principal | `0`, `20`–`24` |
| `menu.c` | créditos | `1`, `23` |
| `menu.c` | menu de escolha / seleção de participante | `2`, `3`, `4`–`15` |
| `menu.c` | seleção de perfil/personagem/carta/dados/etc. | `80`–`88`, `90`–`219` |
| `menu.c` | pausa | `311`, `312`, `328`–`336` |
| `menu.c` | opções | `337`–`342` |
| `menu.c` | ajuda | `349`–`374` |
| `game.c` | prova do líder | `30`–`34`, `198`–`219`, `343` |
| `game.c` | voto do líder | `40`–`43`, `344` |
| `game.c` | voto do grupo | `50`–`54`, `345` |
| `game.c` | votação do público / resultado final | `60`–`64`, `220`–`223`, `346`, `347` |
| `simulation.c` | dia/data e eventos semanais | `300`–`307`, `343`–`348` |
| `hud.c` | popularidade, características, relacionamentos | `308`–`310`, `355`–`379`, `450`–`470` |
| `house_render.c` | status/overlays de ação | `450`–`470`, `465`–`470` |
| `autonomy.c` | ações sociais/físicas e bloqueios por nível baixo | `375`–`398`, `399`–`416` |

Strings ainda não referenciadas em `src/`: tratar toda a `STRING_TABLE` como não referenciada até `grep` confirmar; priorizar grupos de menu, votação, ajuda, ações e HUD.

## 3. Patch mínimo sugerido (gnu99, compatível com `-DBBB_SDL_STUB`)

```c
/* Em cada arquivo consumidor, incluir o módulo embutido. */
#include "strings.h"   /* ajustar nome real se diferente */

/* Helper neutro: não depende de SDL/DirectDraw. */
static inline const char *ui_text(int id)
{
    return string_get(id);
}

/* Exemplo mínimo em menu.c */
static void menu_draw_main(void)
{
    draw_text(10, 10, ui_text(0));          /* "Menu Principal" */
    draw_button(10, 40, ui_text(20));       /* "Jogar" */
    draw_button(10, 70, ui_text(21));       /* "Continuar Jogo" */
    draw_button(10, 100, ui_text(22));      /* "Ajuda" */
    draw_button(10, 130, ui_text(23));      /* "Créditos" */
    draw_button(10, 160, ui_text(24));      /* "Sair do Jogo" */
}

/* Exemplo mínimo em autonomy.c */
static int autonomy_can_do_action(int actor, int action_id, char *reason, size_t reason_sz)
{
    if (energy_too_low(actor)) {
        snprintf(reason, reason_sz, ui_text(377), action_name(action_id));
        return 0;
    }
    return 1;
}
```

Observação: `draw_text`, `draw_button`, `action_name` são **inferências** de API de apresentação; substituir pelos nomes reais do projeto.

## 4. Asserts de selftest nomeados

```c
/* selftest_strings_binding.c */
void test_strings_main_menu_bound(void)
{
    ASSERT_STR_EQ(ui_text(0), "Menu Principal");
    ASSERT_STR_EQ(ui_text(20), "Jogar");
    ASSERT_STR_EQ(ui_text(24), "Sair do Jogo");
}

void test_strings_leader_flow_bound(void)
{
    ASSERT_STR_EQ(ui_text(30), "Prova do Líder");
    ASSERT_STR_EQ(ui_text(33), "O Líder desta semana é:");
    ASSERT_STR_EQ(ui_text(42), "Escolha o eliminado");
}

void test_strings_group_public_flow_bound(void)
{
    ASSERT_STR_EQ(ui_text(51), "Escolha o seu voto");
    ASSERT_STR_EQ(ui_text(60), "Votação do Público");
    ASSERT_STR_EQ(ui_text(63), "O Eliminado pelo Público foi:");
}

void test_strings_help_and_options_bound(void)
{
    ASSERT_STR_EQ(ui_text(349), "Ajuda");
    ASSERT_STR_EQ(ui_text(333), "Deseja realmente abandonar o jogo?");
    ASSERT_STR_EQ(ui_text(371), "- Esc: Abre o menu e pausa o jogo");
}

void test_strings_hud_and_autonomy_bound(void)
{
    ASSERT_STR_EQ(ui_text(355), "Nível de Aceitação:");
    ASSERT_STR_EQ(ui_text(375), "Seu Nível de Aceitação está muito baixo para %s");
    ASSERT_STR_EQ(ui_text(380), "Conversar");
    ASSERT_STR_EQ(ui_text(416), "Entrar");
}
```