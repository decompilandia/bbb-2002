# Auditoria: módulo `party` (festa)

## Evidências (funções/linhas do código fornecido)

- `party_init` (linhas ~12-23): inicializa `s_active=false`, `s_day=-1`, `s_theme=-1`, `s_guest_count=0`, zera `s_guests`.
- `party_shutdown` (linhas ~25-36): idem, marca `s_initialized=false`.
- `party_start` (linhas ~38-52): valida `s_initialized`, `theme>=0`, `day>=0`; seta ativo, dia, tema, zera guests.
- `party_end` (linhas ~54-59): apenas `s_active=false` se inicializado e ativo. **Não limpa** `s_guests`, `s_guest_count`, `s_day`, `s_theme`.
- `party_is_active` (linhas ~61-64): `s_initialized && s_active`.
- `party_get_day`/`party_get_theme` (linhas ~66-80): retornam `-1` se não inicializado/ativo.
- `party_theme_name` (linhas ~82-87): sempre retorna `NULL` (comentário: zero strings de tema no original).
- `party_add_guest` (linhas ~89-108): valida inicializado/ativo, id>=0, capacidade, duplicata.
- `party_guest_count` (linhas ~110-116): checa apenas `s_initialized` (não `s_active`).
- `party_has_guest` (linhas ~118-128): checa `s_initialized` e id>=0, mas **não** `s_active`.
- `party_fun_bonus` (linhas ~130-145): checa `s_initialized && s_active`; retorna `1.0f` se guest, senão `0.0f`.

Relação com bigfone/anjo: **não evidenciada** no módulo — nenhuma referência a bigfone/anjo, disparo de evento externo ou efeito além de `party_fun_bonus`. (inferência) A integração, se existir, ocorre em outro módulo não fornecido.

## Gaps ordenados por impacto jogável

1. **(Alto) Guests persistem após `party_end`.** `party_guest_count` e `party_has_guest` não verificam `s_active`, então após encerrar a festa o sistema ainda reporta convidados. Sistemas externos que consultam essas funções podem aplicar efeitos de festa fora dela. `party_fun_bonus` já protege via `s_active`, mas a inconsistência de estado é o gap principal.
2. **(Alto) `party_end` não limpa estado.** `s_guests`/`s_guest_count` (e `s_day`/`s_theme`, embora getters protejam) permanecem sujos entre `end` e próximo `start` (o `start` zera guests, mas a janela intermediária expõe estado stale).
3. **(Médio) `party_theme_name` sempre `NULL`.** UI não exibe nome de tema. Comentário indica fidelidade ao original (zero strings), então manter comportamento, mas documentar como limitação conhecida. (inferência) Se o jogo original exibia tema, falta tabela de strings — não evidenciado.
4. **(Baixo) `party_start` não valida limite superior de `theme`.** Aceita qualquer `theme>=0`. Sem tabela de temas, não há como validar; gap menor.
5. **(Baixo) Sem `party_remove_guest`/capacidade dinâmica.** Não evidenciado no original; manter.
6. **(Informativo) Sem disparo/efeitos além de fun_bonus.** O módulo não implementa "disparo" de festa nem efeitos de anjo/bigfone; se existirem, estão fora deste módulo. (inferência)

## Patch C mínimo pronto para aplicar

```diff
--- a/party.c
+++ b/party.c
@@ -54,6 +54,12 @@ void party_end(void) {
     if (!s_initialized || !s_active) {
         return;
     }
     s_active = false;
+    s_day = -1;
+    s_theme = -1;
+    s_guest_count = 0;
+    memset(s_guests, 0, sizeof(s_guests));
 }
 
@@ -110,6 +116,9 @@ int party_guest_count(void) {
     if (!s_initialized) {
         return 0;
     }
+    if (!s_active) {
+        return 0;
+    }
     return s_guest_count;
 }
 
@@ -118,7 +127,7 @@ bool party_has_guest(int participant_id) {
-    if (!s_initialized || participant_id < 0) {
+    if (!s_initialized || !s_active || participant_id < 0) {
         return false;
     }
     for (int i = 0; i < s_guest_count; ++i) {
```

## Teste headless proposto

```c
#include "party.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    assert(party_init());
    assert(!party_is_active());
    assert(party_start(5, 2));
    assert(party_is_active());
    assert(party_get_day() == 5);
    assert(party_get_theme() == 2);
    assert(party_add_guest(10));
    assert(party_add_guest(20));
    assert(!party_add_guest(10));          /* duplicata */
    assert(party_guest_count() == 2);
    assert(party_has_guest(10));
    assert(party_fun_bonus(10) == 1.0f);
    assert(party_fun_bonus(99) == 0.0f);

    party_end();
    assert(!party_is_active());
    assert(party_get_day() == -1);
    assert(party_get_theme() == -1);
    assert(party_guest_count() == 0);      /* gap #1/#2 corrigido */
    assert(!party_has_guest(10));
    assert(party_fun_bonus(10) == 0.0f);

    /* re-start limpo */
    assert(party_start(7, 1));
    assert(party_guest_count() == 0);
    assert(party_add_guest(30));
    assert(party_guest_count() == 1);

    party_shutdown();
    assert(!party_is_active());
    assert(party_guest_count() == 0);
    printf("party_headless: OK\n");
    return 0;
}
```

Compilar com `cc -std=c99 -Wall -Wextra party.c test_party.c -o test_party && ./test_party`. (inferência) Ajustar include path conforme projeto.