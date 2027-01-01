# frente 27 - credits-validacao (beam)

TAREFA: auditar credits: linha fora de faixa, NULL, buffer curto.

---

| Bug | Cenário | Correção mínima em C |
|---|---|---|
| `credits_line()` retorna `NULL` para índice inválido | caller faz `strlen/printf` sem checagem e quebra | `if (index < 0 \|\| index >= g_count) return "";` |
| `credits_copyright()` propaga `NULL` de `menu_get_string(16)` | tela de créditos dereferencia ponteiro nulo | `const char *s = menu_get_string(16); return s ? s : "";` |
| validação só do 1º byte (`while (...)` sem avanço) | bytes inválidos após o primeiro entram em `g_lines` | `for (i = 0; i < (int)len; i++) if (!line_byte(buf[pos + i])) { ok = 0; break; }` |
| cor da tag não validada (`color = buf[...] - '0'`) | `<C=9>` gera cor inválida/negativa | aceitar só `buf[pos + 3] == '4' \|\| buf[pos + 3] == '7'` antes de `pos += 5` |
| buffer/UTF-8 | `put_utf8` já reserva o `'\0'`; condição `< cap` está correta | não alterar `pos + N < cap` |

```c
const char *credits_line(int index) {
    if (index < 0 || index >= g_count) return "";
    return g_lines[index];
}

const char *credits_copyright(void) {
    const char *s = menu_get_string(16);
    return s ? s : "";
}

/* dentro de credits_load(), antes do strip da tag */
if (len >= 5 && buf[pos] == '<' && buf[pos + 1] == 'C' &&
    buf[pos + 2] == '=' && buf[pos + 4] == '>' &&
    (buf[pos + 3] == '4' || buf[pos + 3] == '7')) {
    color = buf[pos + 3] - '0';
    pos += 5;
    len -= 5;
}

/* validacao completa da linha */
int i = 0, ok = 1, color = 0;
for (i = 0; i < (int)len; i++) {
    if (!line_byte(buf[pos + i])) { ok = 0; break; }
}
if (!ok) break;
```

```c
int credits_selftest(void) {
    credits_shutdown();
    if (credits_count() != 0) return 0;
    if (credits_line(-1) == NULL || credits_line(0) == NULL) return 0;
    if (credits_line(-1)[0] != '\0') return 0;
    if (credits_color(-1) != 0) return 0;
    if (credits_copyright() == NULL) return 0;
    if (!credits_load()) return 0;
    if (credits_count() <= 0 || credits_count() > CREDITS_MAX_LINES) return 0;
    for (int i = 0; i < credits_count(); i++) {
        const char *line = credits_line(i);
        if (line == NULL || strlen(line) >= CREDITS_LINE_MAX) return 0;
        int color = credits_color(i);
        if (color != 4 && color != 7) return 0;
    }
    if (credits_line(credits_count())[0] != '\0') return 0;
    return 1;
}
```
