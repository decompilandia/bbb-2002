# Frente 12 — PortMaster: pacote, launcher e teste headless

## Evidência usada (nada inventado)

Arquivos originais extraídos do jogo Windows (mesmos caminhos lidos por
`src/dat.c` e citados em `src/dat.h`), conferidos byte a byte:

| Arquivo | Bytes | SHA-256 |
|---|---:|---|
| `extracted/BBB.DAT` | 24261121 | `76f3d92dd2739cee5fb509965ffc2cc628ac9bc967ae9957d00f8b11e28d95d9` |
| `extracted/BBBSOUND.DAT` | 23654868 | `0d2b60f0842c97586dae964a097332df687d29a6dd627e7737af303a2bb49bb8` |
| `extracted/BBBMUSIC.DAT` | 9270460 | `dd7083699c84c7f24236e1796a78accda70b8d83a256556676635c381fceb5ef` |

- O tamanho de `BBB.DAT` é o mesmo documentado em `src/dat.h` e o loader
  original valida o caminho/DAT em `0x423fe0` (referência já usada em
  `src/main.c:269`).
- O executável original (`WinMain` em `0x40e860`, base de `src/main.c`) não
  contém constante SHA-256: os digests acima são identidade dos arquivos
  empacotados, não uma regra de gameplay.
- O port lê `bbb.cfg`, `bbb_save.sav` e `extracted/BBB.DAT` relativos ao
  diretório de trabalho (`src/main.c:76,160,492`), então o launcher fixa o
  diretório do jogo e apenas repassa os argumentos.
- Opções headless (`--play`, `--season`, `--selftest`, `--verify-dat`,
  `--screenshot*`, `--help`, `--ajuda`, `--creditos`) são tratadas em
  `main()` antes de `SDL_Init` (`src/main.c`), portanto rodam sem X11/display.

## Implementado

1. `src/portmaster.h` / `src/portmaster.c`
   - Constantes de tamanho/SHA-256 dos três DATs originais.
   - SHA-256 de arquivo em C (tabela padrão, sem dependência externa) e
     `portmaster_verify_file/dat/sound/music` com códigos de erro
     (`PORTMASTER_ERR_OPEN/READ/SIZE/HASH`).
2. `src/main.c`
   - Opção `--verify-dat [arquivo]` (default `extracted/BBB.DAT`): valida
     tamanho + SHA-256 antes de qualquer `SDL_Init` e retorna 0/1.
3. `bbb2002.sh` (reescrito)
   - Resolve o próprio diretório (pacote `bbb2002/`), acha `bbb2002` ou `bbb`.
   - Exige `extracted/BBB.DAT` e chama `--verify-dat` antes de executar.
   - Headless: não inicia `gptokeyb` nem exporta driver de vídeo; repassa
     `"$@"` (inclui `--play`, `--season`, `--selftest`, `--verify-dat`).
   - Janela: defaults `SDL_VIDEODRIVER=kmsdrm`, `SDL_AUDIODRIVER=alsa`
     (sobrescrevíveis pelo ambiente) e `gptokeyb bbb2002 -c bbb2002.gptk`.
   - `cd` para o diretório do jogo, então `bbb.cfg`/`bbb_save.sav` ficam ali.
4. `tools/package-portmaster.sh`
   - Confere os três SHA-256 antes de empacotar.
   - Gera `bbb-2002-portmaster.tar.gz` com `BBB 2002.sh` (entrada PortMaster)
     + `bbb2002/` (binário, launcher, `bbb2002.gptk`, `extracted/*.DAT`,
     `COMO-JOGAR.md`) + `SHA256SUMS`.
5. `tools/test-portmaster.sh`
   - Empacota em diretório temporário, extrai e roda sem `DISPLAY`:
     `--verify-dat`, `--selftest`, `--play 100`, `--season 2002`.
   - Trunca `BBB.DAT` no pacote e confirma que o launcher rejeita.
6. `Makefile`
   - `make test` agora roda `--selftest`, `--play 100`, `--season 2002`
     (item 15 do plano).
   - Novos alvos `portmaster-package` e `portmaster-test`.
7. `src/selftest.c` — 5 asserts novos:
   - vetores públicos SHA-256 (`"abc"` e vazio);
   - `BBB.DAT` original confere (tamanho 24261121 + hash);
   - rejeita tamanho errado, hash errado e arquivo ausente;
   - `BBBSOUND.DAT`/`BBBMUSIC.DAT` originais conferem;
   - `bbb2002.sh` executável, `bbb2002.gptk` presente e script contém
     validação/headless/gptokeyb.

## Inferências / limites (marcados)

- Estrutura de pacote `BBB 2002.sh` na raiz + pasta `bbb2002/` segue o
  layout usual de launcher PortMaster; não vem do executável original
  (Windows, EXE único). A pasta pode ser extraída em `/roms/ports`.
- `SDL_VIDEODRIVER=kmsdrm`: o plano citava `KMSDRM`; usado minúsculo porque
  é o nome canônico do driver SDL2, e o valor pode ser sobrescrito.
- `--verify-dat` é verificação de empacotamento; o jogo não muda regras.
- Resultado local: `make` sem warnings (`-Wall -Wextra`), `make test` verde,
  `sh tools/test-portmaster.sh` -> `PortMaster headless: OK`.
