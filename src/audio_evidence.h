/*
RELATORIO — FRENTE 1 / AUDIO REAL — 2027-01-01

Escopo: apenas src/audio*.c/h e src/sdl_dyn.c/h. Os WAVs e logs de verificacao
ficam em /tmp/bbb-audio-final; podem ser regenerados pelo comando abaixo.
Nenhum audio foi sintetizado, substituido ou obtido de outra fonte.
O .git do workspace esta montado somente para leitura e impede criar
index.lock. O commit e os arquivos de transferencia sao produzidos
em um checkout temporario /tmp/bbb-audio-commit-*, sem push. As alteracoes
de codigo continuam presentes no workspace para a integracao sequencial.

FONTES E CORRECOES DAS ANALISES ANTIGAS

1. decomp/clean/clean-02.c, 00403240: abre [SOUND], depois [MUSIC], e chama
   004359a0(22050,16,1,...). O ultimo 1 e nChannels. 00403530 aplica 75% do
   master a musica e 100% aos efeitos. clean-03.c, 00403620, le count e
   count*8 pares {offset_relativo,tamanho}, somando ftell apos a tabela.
   00403940 faz fread diretamente no buffer; nao ha codec comprimido aqui.
2. O corpo completo do loader Sound.cpp 00434700 nao foi preservado em
   decomp/clean. Esta em ghidra-out/decompiled.c:31543. Ele le header 0x124,
   count*0x28 registros, pools*100 descritores, depois PCM sequencial.
   O formato mono dos efeitos tambem e explicito na chamada 00434d80(...,1).
   Registro: max_instancias em +10, bytes PCM em +14, offset persistido em
   +30, grupo em +34, prioridade em +38, loop em +39 (offsets decimais).
   O loader SOBRESCREVE +30 com ftell antes de ler cada clip. Os offsets
   persistidos dos arquivos locais estao 8 bytes atrasados: nao sao usados.
3. O diretorio original e {uint32 count; {char tag[32]; uint32 offset}[count]},
   conforme 0042a170. Os arquivos locais perderam count=1 na extracao:
   comecam diretamente na tag; offset 0x28 deve ser ajustado em -4.
   Portanto a secao comeca em 0x24, nao 0x28. O parser tambem aceita o
   diretorio original completo; o selftest restaura count=1 e verifica isso.
4. Prova independente contra Big Brother Brasil/Setup.dat:
   tag [SOUND] em 0x204e0da, precedida por count=1; os primeiros 0x8ea36c
   bytes do DAT local sao identicos ao trecho do instalador nessa posicao.
   tag [MUSIC] em 0x1776c1e, precedida por count=1; idem para 0x8d74b8 bytes.
   A extracao antiga de BBBSOUND inclui 14.306.920 bytes posteriores a secao
   (iniciam com PAF 2.0). BBBMUSIC inclui 4 bytes da proxima entrada. Nenhum
   desses bytes e reproduzido. O suposto FORM em 0x168e382 e o texto
   "FORMIDADE COM AS" da licenca, nao um container AIFF.

LAYOUT PROVADO / OFFSETS ABSOLUTOS NOS DAT LOCAIS

BBBSOUND:
  0x000024 header (0x124 bytes)
  0x000128 limite de vozes=8; 0x12c slots=10; 0x130 pools=12;
  0x000134 efeitos=51; 0x138 Hz=22050; 0x13c bits=16;
  0x000140 intervalo minimo de repeticao=120000 ticks de 100 ns = 12 ms.
  0x000148 51 registros * 40 bytes; 0x940 12 descritores * 100 bytes;
  0x000df0 inicio PCM; 0x8ea36c fim exclusivo (9.344.380 bytes PCM).
  Loops originais: IDs 25,27,28,29,31,32; todos os outros sao one-shot.

  ID decimal  offset      bytes    duracao (s)  uso comprovado
  19 / 0x13   0x15e0d8      5336      0.120998  clique/comando UI
  23 / 0x17   0x166daa     12160      0.275737  selecao no voto do grupo
  35 / 0x23   0x2e79a6     48896      1.108753  resultado/eliminacao
  36 / 0x24   0x2f38a6    440974      9.999410  abre votacao publica
  50          0x87e8b0    441020     10.000454  ultimo clip delimitado

BBBMUSIC:
  0x24 count=2; 0x28 tabela de 2 pares offset/tamanho; 0x38 inicio PCM.
  faixa 0: offset 0x000038, bytes 0x56c000 = 5.685.248, 128.917188 s.
  faixa 1: offset 0x56c038, bytes 0x36b480 = 3.585.152,  81.295964 s.
  fim exclusivo 0x8d74b8. 0040f5b0 inicia faixa 0. 00403b60 retorna
  (faixa_seguinte == 0), alternando 0 -> 1 -> 0 ao esgotar os bytes.
  Isso tambem foi conferido em bbb.asm:403b60 (xor/test/sete/ret).

MAPEAMENTO E INTEGRACAO

AUDIO_EV_CLICK -> 19: clean-11.c 00412420 chama 004035b0(...,0x13,100)
para os comandos do menu; filtered/clean-05.c 0040aa30 faz o mesmo na UI.
AUDIO_EV_PAREDAO_FORMED -> 36: filtered/clean-09.c 00410530 seleciona os
2 indicados, ou todos os 3 finalistas, calcula a distribuicao publica e
chama 004035b0(...,0x24,100). O dispatcher original 0040f2d0 faz estado
0xe -> 0xf (004117a0). start_public() ja emite o evento no porte.
AUDIO_EV_ELIMINATION -> 35: clean-10.c / filtered/clean-10.c 004117e0 zera
(&DAT_004491cc)[DAT_004491e2] (participante eliminado) e toca 0x23.
AUDIO_EV_VOTE_CAST -> 23: clean-11.c 00412a50, selecao de participante no
voto do grupo. A API esta mapeada; o porte ainda nao emite esse evento.
DAY_CHANGE, PHASE_CHANGE e WINNER ficam sem som: nao foi provado um efeito
proprio nesses pontos. Nao se conservou a antiga tabela arbitraria 1..7.

main.c emite CLICK apenas nos cliques da casa: os comandos do menu ainda
precisam emitir AUDIO_EV_CLICK para terem o som original. Nao se alterou
menu.c/main.c, reservados a outras frentes/integracao pelo briefing.
Nao foram ligados sons de proximidade/acoes sem os eventos e parametros
originais (004210a0 tem atenuacao espacial e precisa de integracao propria).

O header audio_events.h adapta somente sound_init()/sound_shutdown() do
main existente. Isso ativa o backend tambem no build padrao BBB_SDL_STUB,
onde modules_init() exclui a chamada explicita a audio_events_init(). A
inicializacao e idempotente; uma indisponibilidade de audio permite que a
janela continue. audio_events_available() distingue ausencia de dispositivo.
Os bancos sao procurados ao lado do BBB.DAT ativo, depois na raiz/data/
extracted. Funciona com caminho absoluto e cwd diferente, sem reabrir dat.c.

SDL2 E LIMITES DA RECONSTRUCAO

sdl_dyn_audio_* resolve InitSubSystem, OpenAudioDevice, PauseAudioDevice,
Lock/UnlockAudioDevice, CloseAudioDevice e QuitSubSystem por dlopen/dlsym.
Nao inclui headers de audio, nao usa SDL_mixer, nem abre dispositivo em
--selftest/--play no build padrao. Callback entrega S16LE mono 22050 Hz;
SDL converte para o dispositivo. Fechar aguarda o callback antes de liberar
PCM. O callback nao le arquivos nem aloca memoria. Alteracoes de estado
usam o lock do dispositivo; ganhos sao aplicados uma vez, com saturacao S16.

00435570 prova 8 vozes ativas em 10 slots, limites de instancias, grupo,
prioridade e bloqueio de repeticao em 12 ms. Esses campos sao preservados.
O relogio de repeticao usa frames PCM (resolucao 1/22050 s), em lugar de
GetTickCount*10000 do original. Isso e uma adaptacao de backend explicita;
nao e promessa de reproducao temporal identica do agendador DirectSound.
00434480 perdeu sua expressao x87 na decompilacao. bbb.asm:00434630..
00434679 e os doubles do EXE em 00442690/98/a0 (-1000, 2, 100) provam:
  indice DS = trunc(-1000 * log2(100 / percentual))
  amplitude = 10^(indice DS / 2000)
00403530 aplica 75% ao INDICE percentual da musica antes dessa curva.
A 100% do master: efeitos = 1, musica = 0,62015464 (indice DS -415),
e nao 0,75 de amplitude. A 50%: efeitos = 0,31622777 (indice -1000),
musica em indice percentual 37 = 0,19186687 (indice DS -1434). A tabela
Q24 e calculada uma vez na inicializacao; callback usa somas int64, sem
pow/log/alocacao/I/O. Volume 0 silencia. A aritmetica libm moderna e a
quantizacao Q24/PCM substituem x87 e a mixagem DirectSound; nao se afirma
identidade bit a bit com o driver antigo. O buffer SDL de 1024 frames e
uma escolha operacional, nao um parametro provado do original.

Integracao corrigida na frente painel de opcoes (2027-01-01): config_apply
encaminha o percentual a audio_events_set_volume nos dois builds, tanto na
inicializacao quanto no ajuste. Conversao (percentual*128+99)/100 preserva
os 101 indices originais ao voltar a percentual inteiro no mixer; truncar
percentual*128/100 perdia um ponto em varios valores (por exemplo 99).

REPRODUCAO DAS VERIFICACOES

mkdir -p /tmp/bbb-audio-final
cc -O2 -Wall -Wextra -Werror -std=gnu99 -DBBB_SDL_STUB \
  -DBBB_AUDIO_SELFTEST -Isrc src/audio_selftest.c src/audio_dat.c \
  src/audio_mixer.c src/audio_events.c src/sdl_dyn.c src/dat.c \
  -o /tmp/bbb-audio-final/audio-selftest -ldl -lm
/tmp/bbb-audio-final/audio-selftest /tmp/bbb-audio-final

Resultado: 15.396 verificacoes com extracao (15.343 sem escrever WAVs).
53 WAVs produzidos: sound-00..50.wav, music-00..01.wav. Os PCM de todos
foram comparados byte a byte com offsets obtidos independentemente em
Python; wave e ffprobe validaram PCM S16LE, mono, 22050 Hz, 16 bits.
Inclui diretorio completo/restaurado, truncamentos, overflow, formato
invalido, limites de vozes/instancias, repeticao, loops, fim de clip,
alternancia das faixas sem lacuna, volume, mute, saturacao positiva e
negativa e callback real SDL2 (driver dummy) recebendo PCM nao nulo.
Inicializacao repetida, encerramento repetido, driver inexistente e
recuperacao posterior tambem passaram.

Build do jogo com -Wall -Wextra -Werror: sem warnings.
./bbb --selftest: 72 passed, 0 failed (inclui a frente TALK ja integrada).
make window-test: passou com SDL2 real/dummy, eventos reais, readback RGB565,
9 eliminacoes, final de tres e reinicio; inicializacao de 51 efeitos e 2
musicas aparece no log. Screenshot da eliminacao inspecionado visualmente.
ASan + UBSan: passou com ASAN_OPTIONS=detect_leaks=0. A deteccao de
vazamentos foi desativada; nao foi validada nesta verificacao.
ldd bbb: apenas libc, libm e loader; SDL2 carregado em runtime, sem mixer.

ARTEFATOS DA VERIFICACAO
/tmp/bbb-audio-final/extraction.log: os 53 IDs, offsets, tamanhos e duracoes.
/tmp/bbb-audio-final/source-proof.log: comparacao independente com Setup.dat.
/tmp/bbb-audio-final/wav-proof.log: comparacao de todos os PCM e hashes WAV.
/tmp/bbb-audio-final/sanitized.log: ASan/UBSan e callback SDL2 dummy.
/tmp/bbb-audio-final/window.log: integracao com janela SDL2 e ciclo completo.
/tmp/bbb-audio-final/eliminacao.png: screenshot inspecionado visualmente.
/tmp/bbb-audio-final/commit-location.txt: checkout e base do commit local.
/tmp/bbb-audio-final/audio-real.bundle e audio-real.patch: commit transportavel.
Nao se testou saida em alto-falante fisico: o driver de verificacao e dummy.

SHA256 DOS DAT LOCAIS
BBBSOUND 0d2b60f0842c97586dae964a097332df687d29a6dd627e7737af303a2bb49bb8
BBBMUSIC dd7083699c84c7f24236e1796a78accda70b8d83a256556676635c381fceb5ef

SHA256 DOS WAVS DE AMOSTRA (incluindo header RIFF)
sound-19.wav b4e102bb02464d95dd19833ad7efc577b1605451eb9e0a7cba804b73d5fc2037
sound-35.wav d9771760cbcb218419920a59001b8aa9a400d8f359526935a8fc70cce1f41473
sound-36.wav 2636dba010ad69e0775a8df5ba6e2041465414491de0ad43df7540c448d4c147
music-00.wav 70821fe531436fc084e33030dfa40e5bc4195809d7a9e233dad38e9d27a5a342
music-01.wav b58d83526aece021ad45d90a6223add0b8af8eeac87256304a2ca2a785279a1e
*/
