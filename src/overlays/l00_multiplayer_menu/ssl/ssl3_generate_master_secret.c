/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Type3 {
    u8 pad0[0x104];
    s32 f104;
    s32 f108;
} Type3;

typedef struct Type1 {
    u8 pad0[0x54];
    char *f54;
    u8 pad58[0xDC - 0x58];
    Type3 *fDC;
    u8 padE0[0x128 - 0xE0];
    s32 f128;
} Type1;

extern s32 libc_strlen(char *);
extern s32 func_L00_00519490(s32 arg0, s32 arg1);
extern void evp_digest_update(s32 arg0, char *arg1, s32 arg2);
extern void evp_digest_final(s32 arg0, char *arg1, s32 *arg2);
extern char *ssl3_master_secret_salts[];

/* Derives the SSL 3.0 master secret from the premaster secret in three rounds, each a SHA-1 of a
   letter salt, the secret and both random values folded in with MD5. Returns the bytes written,
   or 0 if a digest cannot be set up. */
s32 ssl3_generate_master_secret(Type1 *ssl, char *out, char *premaster, s32 premaster_length) {
    char buf[0x20];
    s32 digest_length;
    s32 i;
    s32 written;
    char **salt;

    written = 0;
    i = 0;
    salt = ssl3_master_secret_salts;
    do {
        if (func_L00_00519490(ssl->f128, ssl->fDC->f108) == 0) {
            return 0;
        }
        evp_digest_update(ssl->f128, *salt, libc_strlen(*salt));
        evp_digest_update(ssl->f128, premaster, premaster_length);
        evp_digest_update(ssl->f128, ssl->f54 + 0x64, 0x20);
        evp_digest_update(ssl->f128, ssl->f54 + 0x44, 0x20);
        evp_digest_final(ssl->f128, buf, &digest_length);
        if (func_L00_00519490(ssl->f128, ssl->fDC->f104) == 0) {
            return 0;
        }
        i++;
        evp_digest_update(ssl->f128, premaster, premaster_length);
        salt++;
        evp_digest_update(ssl->f128, buf, digest_length);
        evp_digest_final(ssl->f128, out, &digest_length);
        out += digest_length;
        written += digest_length;
    } while (i < 3);
    return written;
}
