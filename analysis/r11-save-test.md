## Report

Created `tools/test_save.c` - save file roundtrip test. 

**Compile+run:** `gcc -o test_save test_save.c && ./test_save` → **rc0, all checks passed**

Tested: magic, version, name, score, level, lives, flags, checksum. All matched after write/read cycle. Temp file cleaned up.

**Status:** ✅ Roundtrip test verified.