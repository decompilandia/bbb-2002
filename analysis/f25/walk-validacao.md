# frente 25 - walk-validacao (auditoria manual)

Swarm falhou neste item (NIM 429, Beam timeout); auditoria feita lendo src/walk.c.

- `walk_direction(idx, NULL, &dy)` dereferenciava NULL. Corrigido: retorna sem tocar.
- `walk_blocked(NaN, y)` com mapa carregado: comparacoes falsas e cast
  `(unsigned)(NaN/12)` e UB. Corrigido: nao finito = bloqueado.
- `walk_update` ja recusava dt nao finito/<=0; `walk_order` ja validava
  indice/eliminado e limitava destino a 671x479.
