/*
 * Frente 14: auditoria de fidelidade tela a tela (PARIDADE.md).
 * Cada tela lista os IDs de STRING original que ela pode exibir; a auditoria
 * falha quando algum ID nao existe na tabela original ou esta vazio.
 */
#ifndef BBB_AUDIT_H
#define BBB_AUDIT_H

#include <stdbool.h>

/* Runs all screen/string/sprite checks. Returns number of divergences. */
int audit_run(bool verbose);
const char *audit_report(void);

#endif /* BBB_AUDIT_H */
