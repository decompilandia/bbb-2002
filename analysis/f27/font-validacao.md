# frente 27 - font-validacao (nemotron)

TAREFA: auditar font: caractere fora da tabela, coordenadas fora de 640x480, NULL.

---

Nenhum bug concreto encontrado. O código valida índices de glifo (0-223), faz clipping em 640×480, checa ponteiros NULL, usa aritmética inteira segura e gerencia memória corretamente (init/load/shutdown idempotentes). Todas as entradas inválidas são tratadas sem UB.
