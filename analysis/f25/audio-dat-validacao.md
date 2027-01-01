# frente 25 - audio-dat-validacao (beam)

TAREFA: auditar audio_dat: indice fora do DAT, tamanho invalido, buffer curto.

---

| Bug | Cenário | Correção mínima em C |
|---|---|---|
| `audio_bank_write_wav` não limita `bank->count` a `AUDIO_BANK_MAX` antes de indexar `bank->clips[id]` | Banco corrompido com `count > 256` e `id < count` acessa fora do array | Adicionar `bank->count > AUDIO_BANK_MAX` no guard |
| `audio_bank_write_wav` não valida `clip->offset + clip->size` contra `bank->size` | `id` válido, mas offset/tamanho apontam fora do DAT/buffer curto | Rejeitar se `clip->size == 0`, `clip->offset > bank->size` ou `clip->size > bank->size - clip->offset` |

Correção pronta para colar:

```c
bool audio_bank_write_wav(const AudioBank *bank, unsigned id, const char *path)
{
    if (!bank || !bank->bytes || bank->count > AUDIO_BANK_MAX ||
        id >= bank->count || !path) return false;
    const AudioClip *clip = &bank->clips[id];
    if (!clip->size || clip->offset > bank->size ||
        clip->size > bank->size - clip->offset) return false;

    /* restante inalterado */
    uint8_t h[44] = {0};
    memcpy(h, "RIFF", 4); put32(h + 4, 36 + clip->size);
    memcpy(h + 8, "WAVEfmt ", 8); put32(h + 16, 16);
    h[20] = 1; h[22] = 1;
    put32(h + 24, bank->rate); put32(h + 28, bank->rate * 2);
    h[32] = 2; h[34] = 16;
    memcpy(h + 36, "data", 4); put32(h + 40, clip->size);
    FILE *f = fopen(path, "wb");
    if (!f) return false;
    bool ok = fwrite(h, 1, sizeof h, f) == sizeof h &&
              fwrite(bank->bytes + clip->offset, 1, clip->size, f) == clip->size;
    if (fclose(f) != 0) ok = false;
    return ok;
}
```

Teste headless para `--selftest`:

```c
static void put32(uint8_t *p, uint32_t n)
{
    for (unsigned i = 0; i < 4; ++i) p[i] = (uint8_t)(n >> (i * 8));
}

static bool selftest_audio_dat(void)
{
    uint8_t dat[64] = {0};
    AudioBank bank = {0}, tmp = {0};

    memcpy(dat, "[MUSIC]", 8);
    put32(dat + 32, 40);
    put32(dat + 36, 1);
    put32(dat + 40, 0);
    put32(dat + 44, 2);

    if (!audio_bank_decode(&bank, dat, 50, true)) return false;
    if (!audio_bank_write_wav(&bank, 0, "/dev/null")) goto fail;

    /* id fora do DAT */
    if (audio_bank_write_wav(&bank, 1, "/dev/null")) goto fail;

    /* buffer curto no decode */
    if (audio_bank_decode(&tmp, dat, 49, true)) goto fail;

    /* count corrompido */
    bank.count = AUDIO_BANK_MAX + 1;
    if (audio_bank_write_wav(&bank, 0, "/dev/null")) goto fail;

    /* offset fora do buffer */
    bank.count = 1;
    bank.clips[0].offset = (uint32_t)bank.size;
    if (audio_bank_write_wav(&bank, 0, "/dev/null")) goto fail;

    audio_bank_free(&bank);
    audio_bank_free(&tmp);
    return true;

fail:
    audio_bank_free(&bank);
    audio_bank_free(&tmp);
    return false;
}
```
