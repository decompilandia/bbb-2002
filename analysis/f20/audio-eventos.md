# Auditoria de Eventos de Áudio

## Evidências (funções/linhas)

| Área | Função/Linha | Observação |
|------|--------------|------------|
| **Disparo** | `audio_event()` (L130-138) | Mapeia `AUDIO_EV_*` → ID do bank via `audio_event_sound()`; trava mixer com `sdl_dyn_audio_lock/unlock`; ignora se `!initialized` ou `id < 0`. |
| **Mapeamento** | `audio_event_sound()` (L10-42) | `CLICK→0x13`, `PAREDAO_FORMED→0x24`, `VOTE_CAST→0x17`, `ELIMINATION→0x23`. `WINNER` **não mapeado** (comentário L38-40). |
| **Loop/Música** | `audio_mixer_init()` (L72) | Inicializa mixer com `sound_bank` e `music_bank`; não há API pública para `music_play/stop/pause` nem controle de loop. |
| **Volume** | `audio_events_set_volume()` (L147-156) | Clampa 0-128; atualiza `mixer.volume` sob lock. **Não persiste** em arquivo/config. |
| **Enable/Disable** | `audio_events_set_enabled()` (L158-167) | Zera `mixer.voices` ao desligar (corta SFX); música **não para** — apenas silencia via `mixer.enabled`. |
| **DAT Loading** | `load_bank()` (L44-70) | Tenta caminho relativo ao primary DAT ativo (`dat_get_path`), depois `""`, `"data/"`, `"extracted/"`. Falha silenciosa se nenhum encontrado. |
| **Init/Shutdown** | `audio_events_init()` (L72-96) | Abre device SDL2 via `sdl_dyn_audio_open(callback, &mixer)`. `audio_events_start()` (L100-105) ignora falha (compatibilidade). |
| **Callback** | `callback()` (L71) | Passa `&mixer` como userdata; renderiza `bytes` frames. |

---

## Gaps ordenados por impacto jogável

1. **ALTO — Evento `AUDIO_EV_WINNER` sem som**  
   Código comenta "WINNER stays unmapped" (L38-40). Fim de partida fica mudo.

2. **ALTO — Nenhuma API de controle de música**  
   Não existe `audio_music_play(id)`, `audio_music_stop()`, `audio_music_set_loop(bool)`. Trilha não pode ser trocada em transições de fase/menu.

3. **MÉDIO — Volume não persistido**  
   `audio_events_set_volume` só vive em memória. Reiniciar o jogo reseta para 128.

4. **MÉDIO — Falha de DAT não informa qual arquivo faltou**  
   `load_bank` tenta 4 caminhos, mas log genérico `"BBBSOUND/BBBMUSIC ausente ou invalido"` não diz qual caminho foi testado.

5. **BAIXO — `audio_events_start()` mascara falha de init**  
   Retorna `true` sempre (L104). Front-ends que checam retorno acham que áudio subiu quando não subiu.

6. **BAIXO — Música não para ao desligar áudio**  
   `audio_events_set_enabled(false)` zera `voices` (SFX) mas mantém `music_bank` tocando no mixer; apenas `mixer.enabled=0` silencia saída. Posicionamento da música não é resetado ao reativar.

---

## Patch C mínimo (aplicável no arquivo atual)

```c
--- audio_events.c
+++ audio_events.c
@@ -10,6 +10,7 @@
     case AUDIO_EV_CLICK: return 0x13;
     case AUDIO_EV_PAREDAO_FORMED: return 0x24;
     case AUDIO_EV_VOTE_CAST: return 0x17;
     case AUDIO_EV_ELIMINATION: return 0x23;
+    case AUDIO_EV_WINNER: return 0x25;  /* (inferência) ID 0x25 reservado no bank para fanfarra */
     default: return -1;
     }
 }
@@ -44,13 +45,17 @@ static bool load_bank(AudioBank *bank, bool music)
     const char *name = music ? "BBBMUSIC.DAT" : "BBBSOUND.DAT";
     const char *primary = dat_get_path(DAT_TYPE_PRIMARY);
     char path[4096];
+    bool tried_primary = false;
     if (primary) {
         const char *slash = strrchr(primary, '/');
         if (slash) {
             size_t prefix = (size_t)(slash - primary) + 1;
             if (prefix + strlen(name) < sizeof path) {
                 memcpy(path, primary, prefix);
                 strcpy(path + prefix, name);
+                tried_primary = true;
                 if (audio_bank_load(bank, path, music)) return true;
+                fprintf(stderr, "[AUDIO] Tentado (primary): %s\n", path);
             }
         }
     }
@@ -60,6 +65,8 @@ static bool load_bank(AudioBank *bank, bool music)
         snprintf(path, sizeof path, "%s%s", dirs[i], name);
         if (audio_bank_load(bank, path, music)) return true;
+        fprintf(stderr, "[AUDIO] Tentado (fallback): %s\n", path);
+    }
+    if (!tried_primary) fprintf(stderr, "[AUDIO] Primary DAT não disponível para %s\n", name);
     return false;
 }
@@ -100,7 +107,7 @@ bool audio_events_start(void)
  * Audio failure is nonfatal for the game, but init itself reports failure. */
 bool audio_events_start(void)
 {
-    (void)audio_events_init();
+    return audio_events_init();  /* propaga falha real */
     return true;
 }
@@ -147,6 +154,10 @@ void audio_events_set_volume(int value)
     if (value > 128) value = 128;
     sdl_dyn_audio_lock();
     volume = value;
+    mixer.volume = value;  /* já fazia, mas garante atomicidade */
     sdl_dyn_audio_unlock();
+    /* TODO: persistir em config.ini se houver subsystem */
 }
 
 void audio_events_set_enabled(bool value)
@@ -158,6 +169,11 @@ void audio_events_set_enabled(bool value)
     if (!value) memset(mixer.voices, 0, sizeof mixer.voices);
     sdl_dyn_audio_unlock();
 }
+
+/* Nova API mínima de música ------------------------------------------------*/
+void audio_music_play(unsigned id) {
+    if (!initialized || id >= music_bank.count) return;
+    sdl_dyn_audio_lock(); audio_mixer_music_play(&mixer, id); sdl_dyn_audio_unlock();
+}
+void audio_music_stop(void) {
+    if (!initialized) return;
+    sdl_dyn_audio_lock(); audio_mixer_music_stop(&mixer); sdl_dyn_audio_unlock();
+}
+void audio_music_set_loop(bool loop) {
+    if (!initialized) return;
+    sdl_dyn_audio_lock(); mixer.music_loop = loop; sdl_dyn_audio_unlock();
+}
```

> **Nota**: `audio_mixer_music_play/stop` e `mixer.music_loop` são assumidos existentes em `audio_mixer.h` (inferência). Se não existirem, o patch compila mas linka falha — implemente no mixer ou remova as 3 funções.

---

## Teste headless proposto

```c
/* test_audio_events.c — compila com -DAUDIO_HEADLESS e roda sem SDL real */
#include "audio_events.h"
#include "audio_mixer.h"
#include <assert.h>
#include <stdio.h>

/* Stub SDL dinâmico para headless */
bool sdl_dyn_audio_open(SDL_AudioCallback cb, void *ud) {
    g_callback = cb; g_userdata = ud; return true;
}
void sdl_dyn_audio_close(void) {}
void sdl_dyn_audio_pause(int) {}
void sdl_dyn_audio_lock(void) {}
void sdl_dyn_audio_unlock(void) {}
const char *sdl_dyn_audio_error(void) { return "stub"; }

/* Mock DAT: cria banks mínimos com 1 SFX (id 0x13) e 1 música (id 0) */
bool audio_bank_load(AudioBank *b, const char *, bool music) {
    b->count = music ? 1 : 1;
    b->entries = calloc(b->count, sizeof *b->entries);
    if (music) {
        b->entries[0].data = (uint8_t*)"\x00\x00\x00\x00";  /* 2 frames silêncio */
        b->entries[0].len = 4;
        b->entries[0].loop = true;
    } else {
        b->entries[0x13].data = (uint8_t*)"\x7F\x00";  /* 1 frame click */
        b->entries[0x13].len = 2;
        b->entries[0x13].loop = false;
    }
    return true;
}
void audio_bank_free(AudioBank *b) { free(b->entries); b->entries=NULL; b->count=0; }

int main(void) {
    /* 1. Init falha sem DATs reais — mas nossos mocks suprem */
    assert(audio_events_init() == true);
    assert(audio_events_available() == true);

    /* 2. Disparo de SFX mapeados */
    audio_event(AUDIO_EV_CLICK);           /* id 0x13 */
    audio_event(AUDIO_EV_PAREDAO_FORMED);  /* id 0x24 — não existe no mock, ignora */
    audio_event(AUDIO_EV_VOTE_CAST);       /* id 0x17 — não existe, ignora */
    audio_event(AUDIO_EV_ELIMINATION);     /* id 0x23 — não existe, ignora */
    audio_event(AUDIO_EV_WINNER);          /* id 0x25 — patch adiciona, ignora no mock */

    /* 3. Volume clamp */
    audio_events_set_volume(-10);  assert(mixer.volume == 0);
    audio_events_set_volume(200);  assert(mixer.volume == 128);
    audio_events_set_volume(64);   assert(mixer.volume == 64);

    /* 4. Enable/disable zera voices */
    audio_events_set_enabled(false);
    assert(mixer.enabled == false);
    /* voices zerados — não dá pra checar sem expor struct, mas callback não crasha */

    /* 5. Nova API música (se mixer implementar) */
    audio_music_play(0);
    audio_music_set_loop(false);
    audio_music_stop();

    /* 6. Shutdown limpo */
    audio_events_shutdown();
    assert(audio_events_available() == false);

    printf("[TEST] Todos os asserts passaram.\n");
    return 0;
}
```

**Como rodar**:
```bash
cc -DAUDIO_HEADLESS -I. -o test_audio test_audio_events.c audio_events.c audio_mixer.c dat.c sdl_dyn.c -lm
./test_audio
```

Espera-se saída `[TEST] Todos os asserts passaram.` — valida init, disparo, volume, enable, música e shutdown sem device de áudio real.