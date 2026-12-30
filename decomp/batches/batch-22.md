| Address | Guessed Name | Category | One-line Purpose | Key Strings/Calls |
|---|---|---|---|---|
| 0043b520 | memmove (CRT) | CRT | Word/byte copy with overlap handling (forward/backward) | Heap/stdlib copy primitive |
| 0043b855 | _close (wrapper) | CRT | Validates fd then closes via FUN_0043b8b2, sets errno on failure | FUN_0043e25c/0043b8b2/0043e2bb |
| 0043b8b2 | _close (core) | CRT | Closes OS handle (CloseHandle), updates fd tables, sets errno | CloseHandle, GetLastError |
| 0043b935 | __freebuf | CRT | Frees FILE buffer allocated by CRT | Heap free, flag bits |
| 0043b960 | _fflush (helper) | CRT | Flushes file buffer; on text mode checks EOF marker | FUN_0043b98e, FUN_0043e2dd |
| 0043b98e | fflush (core) | CRT | Writes buffered data to file / commits buffer | WriteFile-related path |
| 0043b9f3 | (CRT file helper) | CRT | File I/O helper around buffered write/seek | (not fully captured) |
| 0043ba97 | __realloc (heap) | CRT | Reallocates heap block (small-block/HeapReAlloc) with copy | HeapAlloc/HeapReAlloc, FUN_0043b520 |
| 0043bbcf | _msize | CRT | Returns allocated block size (small-block or HeapSize) | HeapSize |
| 0043bc14 | _malloc | CRT | Allocates memory via __nh_malloc | __nh_malloc |
| 0043bc26 | __nh_malloc | CRT | Retry loop calling FUN_0043bc52 / new handler | FUN_0043bc52, FUN_0043db78 |
| 0043bc52 | (heap alloc core) | CRT | Low-level heap allocation wrapper | HeapAlloc |
| 0043bca0 | (CRT helper) | CRT | Small CRT helper (size 18) | (not captured) |
| 0043bcb2 | (CRT helper) | CRT | Small CRT helper (size 62) | (not captured) |
| 0043bcf0 | (CRT helper) | CRT | Small CRT helper (size 41) | (not captured) |
| 0043bd19 | (CRT helper) | CRT | CRT helper (size 90) | (not captured) |
| 0043be17 | (float formatting helper) | CRT | Part of decimal-to-string conversion | FUN_0043ea73/FUN_0043e9fc |
| 0043be78 | (float formatting helper) | CRT | Emits exponent/decimal point in float string | FUN_0043eb90 |
| 0043bf3a | (float formatting) | CRT | Formats double with precision into buffer | FUN_0043ea73/FUN_0043e9fc |
| 0043bf8f | (float formatting) | CRT | Inserts sign/decimal point/digits/exponent | _memset |
| 0043c036 | (CRT helper) | CRT | CRT helper (size 147) | (not captured) |
| 0043c11a | (string insert) | CRT | Shifts string right by n to insert chars | _strlen, FUN_00438c50 |
| 0043c13f | _open / fopen core | CRT | Parses mode string and opens file via FUN_0043ec89 | FUN_0043ec89 |
| 0043c2af | (CRT file helper) | CRT | Buffered/file operation helper (size 200) | (partially captured) |
| 0043c377 | (CRT helper) | CRT | CRT helper (size 101) | (not captured) |
| 0043c3dc | fwrite / buffered write | CRT | Writes buffer to file, handles text-mode CRLF conversion | WriteFile, GetLastError |
| 0043c567 | _stbuf / buffer setup | CRT | Allocates/sets stdio buffer for stdout/stderr | _malloc |
| 0043c5f4 | _ftbuf (buffer teardown) | CRT | Flushes and frees stdio buffer | FUN_0043b98e |