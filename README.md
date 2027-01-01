# BBB 2002 — port em C

Você escolhe um dos doze participantes originais, define seu perfil e controla
esse personagem na casa. Os outros onze agem por conta própria. Clique no chão
para andar e em pessoas ou objetos para abrir ações. Na semana, abra o envelope
do líder, indique alguém se você for líder e registre seu voto no grupo.
O público decide as eliminações e a final entre três participantes.

```sh
make
./bbb
```

Requer o runtime SDL2 para a janela; o build padrão dispensa headers de SDL.
Os dados locais ficam em `extracted/BBB.DAT`. Retratos, atores, móveis, casa,
fonte, bolas e envelope usam os assets originais. Nomes, idades, profissões e
atributos são extraídos de `TYPES`.

![Escolha de participante](docs/visual/fiel-escolha.png)

```sh
make test                 # ./bbb --selftest
make play                 # 700 passos, escolhas automáticas explícitas para CLI
make season               # temporada completa, seed 2002
make visual-test          # DAT, fonte, render e controles de menu
make window-test          # eventos SDL reais e leitura dos pixels apresentados
sh tools/package-playable.sh
```

[Como jogar](COMO-JOGAR.md) descreve os controles. O
[relatório de fidelidade](FIDELIDADE-JOGO.md) relaciona o fluxo implementado aos
IDs das strings, ao manual e ao decomp, incluindo as partes reconstruídas.
As capturas atuais estão em `docs/visual/fiel-*.png`.

O pacote `bbb-2002-jogavel.tar.gz` contém fontes, executável Linux deste ambiente,
DAT locais, ferramentas de verificação, documentação e capturas. Extraia, entre
em `bbb-pacote` e execute `./jogar.sh`; use `make` para recompilar em outra máquina.
Saves e configurações pessoais ficam fora do pacote.

Port e engenharia reversa: **Palhaco Cosquinha**. Jogo e assets originais:
direitos dos respectivos titulares.
