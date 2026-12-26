/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct SslContext {
    u8 pad0[0x104];
    s32 md5_digest;
    s32 sha1_digest;
} SslContext;

typedef struct SslConnection {
    u8 pad0[0x54];
    char *s3;
    u8 pad58[0xDC - 0x58];
    SslContext *fDC;
    u8 padE0[0x128 - 0xE0];
    s32 digest_context;
} SslConnection;

extern s32 libc_strlen(char *);
extern s32 evp_digest_init(s32 arg0, s32 arg1);
extern void evp_digest_update(s32 arg0, char *arg1, s32 arg2);
extern void evp_digest_final(s32 arg0, char *arg1, s32 *arg2);
extern char *ssl3_master_secret_salts[];

/* Derives the SSL 3.0 master secret from the premaster secret in three rounds, each a SHA-1 of a
   letter salt, the secret and both random values folded in with MD5. Returns the bytes written,
   or 0 if a digest cannot be set up. */
s32 ssl3_generate_master_secret(SslConnection *ssl, char *out, char *premaster, s32 premaster_length) {
    char buf[0x20];
    s32 digest_length;
    s32 i;
    s32 written;
    char **salt;

    written = 0;
    i = 0;
    salt = ssl3_master_secret_salts;
    do {
        if (evp_digest_init(ssl->digest_context, ssl->fDC->sha1_digest) == 0) {
            return 0;
        }
        evp_digest_update(ssl->digest_context, *salt, libc_strlen(*salt));
        evp_digest_update(ssl->digest_context, premaster, premaster_length);
        evp_digest_update(ssl->digest_context, ssl->s3 + 0x64, 0x20);
        evp_digest_update(ssl->digest_context, ssl->s3 + 0x44, 0x20);
        evp_digest_final(ssl->digest_context, buf, &digest_length);
        if (evp_digest_init(ssl->digest_context, ssl->fDC->md5_digest) == 0) {
            return 0;
        }
        i++;
        evp_digest_update(ssl->digest_context, premaster, premaster_length);
        salt++;
        evp_digest_update(ssl->digest_context, buf, digest_length);
        evp_digest_final(ssl->digest_context, out, &digest_length);
        out += digest_length;
        written += digest_length;
    } while (i < 3);
    return written;
}
