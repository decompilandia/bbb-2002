/* PortMaster packaging contract for BBB 2002.
 *
 * Evidence: extracted/BBB.DAT, extracted/BBBSOUND.DAT and
 * extracted/BBBMUSIC.DAT are the original Windows data files. Sizes are the
 * same reported by dat.h for the original DATs; SHA-256 values identify the
 * exact original bytes packaged by the PortMaster launcher. The original
 * executable has size/layout checks (DAT loader at 0x423fe0) but no SHA-256
 * constant: the digest here is packaging evidence, not a game rule. */
#ifndef BBB_PORTMASTER_H
#define BBB_PORTMASTER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define PORTMASTER_BBB_DAT "BBB.DAT"
#define PORTMASTER_BBB_DAT_SIZE 24261121ULL
#define PORTMASTER_BBB_DAT_SHA256 \
    "76f3d92dd2739cee5fb509965ffc2cc628ac9bc967ae9957d00f8b11e28d95d9"

#define PORTMASTER_SOUND_DAT "BBBSOUND.DAT"
#define PORTMASTER_SOUND_DAT_SIZE 23654868ULL
#define PORTMASTER_SOUND_DAT_SHA256 \
    "0d2b60f0842c97586dae964a097332df687d29a6dd627e7737af303a2bb49bb8"

#define PORTMASTER_MUSIC_DAT "BBBMUSIC.DAT"
#define PORTMASTER_MUSIC_DAT_SIZE 9270460ULL
#define PORTMASTER_MUSIC_DAT_SHA256 \
    "dd7083699c84c7f24236e1796a78accda70b8d83a256556676635c381fceb5ef"

typedef enum {
    PORTMASTER_OK = 0,
    PORTMASTER_ERR_OPEN = -1,
    PORTMASTER_ERR_READ = -2,
    PORTMASTER_ERR_SIZE = -3,
    PORTMASTER_ERR_HASH = -4
} PortmasterStatus;

/* SHA-256 of a file, lowercase hex + NUL in out_hex[65]. */
bool portmaster_sha256_file(const char *path, char out_hex[65]);

/* Compare size and SHA-256 against the original file identity. */
int portmaster_verify_file(const char *path, unsigned long long expected_size,
                           const char *expected_sha256);
int portmaster_verify_dat(const char *path);
int portmaster_verify_sound(const char *path);
int portmaster_verify_music(const char *path);

const char *portmaster_verify_strerror(int status);

#endif /* BBB_PORTMASTER_H */
