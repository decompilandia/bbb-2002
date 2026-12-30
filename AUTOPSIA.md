# Autópsia — Big Brother Brasil: O Jogo (2002)

Fonte: archive.org/details/bbb-o-jogo, zip de 65 MB baixado 2026-12-29.
Trabalho em ~/workspace/bbb-2002/. Preservação/estudo; sem distribuir assets (direitos Globo).

## Conteúdo do zip (77 arquivos, 87,7 MB descomprimido)
- `Setup.dat` 58,4 MB — instalador customizado da Continuum (formato próprio, header `[INSTALL]`), contém o jogo inteiro embutido sem compressão forte (entropia 5,7–7,8 por bloco de 4 MB).
- `Setup.exe` 471 KB — instalador PE32.
- DirectX 8 redistribuível: directx.cab 14,4 MB, dxnt.cab 10 MB, dsetup32.dll etc. (~26 MB do total é só DirectX).
- Manual em HTML + imagens (jun/2002).

## Executável principal (extraído do Setup.dat em offset 0x9a1d)
- `BBB.exe` 303.104 bytes, PE32 GUI, timestamp 24/06/2002 10:11.
- `.text` 262 KB, `.rdata` 8 KB, `.data` 56 KB, `.rsrc` 4 KB.
- MSVC (Rich header + CRT estática), sem PDB/símbolos, sem debug directory.
- Imports: só KERNEL32, USER32, GDI32, ADVAPI32, SHELL32, **DDRAW.dll, DSOUND.dll**. É DirectDraw 2D puro — nada de Direct3D. O "DirectX 8" é só o redistribuível; a engine é 2D isométrica.
- ~86.760 instruções disassembladas, ~743 alvos de call distintos, ~507 prólogos push ebp → estimativa **600–900 funções**, boa parte CRT/engine.
- Sem proteção/DRM visível: sem packer (entropia normal, imports limpos), sem checagem de CD nas strings.

## Strings reveladoras — estrutura do fonte original
Asserts vazaram a árvore do projeto (E:\WORK\VSS\):
- APP\BBB: main.cpp, game.cpp, Class.cpp, interf.cpp, menu.cpp, object.cpp
- API\DirectX: graph2dhi.cpp/.hpp, font2dhi.cpp, Paf.cpp, Sound.cpp
- API\WinAPI: winkeyboard.cpp, winmouse.cpp
- API\base: General.cpp, hotspot.cpp, strctrl.cpp
- Game Components: fsm.cpp, move.cpp, videopix.cpp
Ou seja: engine própria da Continuum ("API" + "Game Components") com o jogo em ~6 arquivos. Confirma reuso de engine (Outlive/No Limite).

## Assets
Instalados como 3 arquivos: `BBB.DAT`, `BBBMUSIC.DAT`, `BBBSOUND.DAT` (+ SPRITE\SANA.BMP solto).
Dentro do Setup.dat não há BMP/WAV/MP3 reconhecíveis (0 RIFF, 0 BMP válido) → formato customizado **PAF** (Paf.cpp na engine), provavelmente sprites/áudio crus com header próprio, sem criptografia aparente (entropia moderada, strings de texto legíveis no meio).
Screenshot nativo: Shot%04d.bmp. Log: error.log.

## Veredito de dificuldade
- **Decompilar: fácil-médio.** Binário pequeno (262 KB de código), MSVC sem otimização agressiva aparente, sem packer, imports mínimos, nomes de arquivo-fonte nos asserts guiando a separação engine vs jogo. Ghidra deve dar ~700 funções legíveis.
- **Recompilar/portar: médio.** O trabalho real é (1) decodificar o formato PAF dos .DAT, (2) reimplementar a camada DirectDraw/DSound (superfícies 2D, blit, paleta?) sobre SDL2 — superfície pequena, (3) lógica do jogo em si é simulador social simples feito em 2 semanas.
- Comparação: muito menor que BattleBlock (355k blocos) e menor que um decomp GBA típico. Candidato ideal pra testar enxame: funções atômicas, oráculo via Wine rodando o original.
- Próximos passos sugeridos: Ghidra headless pra contagem exata de funções; extrair os 3 .DAT do Setup.dat parseando o formato do instalador (ou rodar instalador no Wine); engenharia reversa do PAF a partir de Paf.cpp decompilado.
