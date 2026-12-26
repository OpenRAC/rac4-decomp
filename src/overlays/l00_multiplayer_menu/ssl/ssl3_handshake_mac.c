/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct SslSession {
    u8 pad0[0x10];
    s32 master_key_length;
    char master_key[1];
} SslSession;

typedef struct SslConnection {
    u8 pad0[0xB0];
    SslSession *fB0;
    u8 padB4[0x128 - 0xB4];
    s32 f128;
} SslConnection;

extern s32 func_0051A6E8(s32 arg0);
extern s32 func_00540E60(s32 arg0);
extern void evp_digest_init(s32 arg0, s32 arg1);
extern void evp_digest_update(s32 arg0, char *arg1, s32 arg2);
extern void evp_digest_final(s32 arg0, char *arg1, s32 *arg2);
extern s32 EVP_MD_CTX_copy(s32 arg0);
extern char ssl3_pad_1[];
extern char ssl3_pad_2[];

/* Computes an SSL 3 handshake MAC: an inner digest of the handshake hash, optional sender label,
   master secret and pad 1, then an outer digest with pad 2. Returns its length, or 0 on failure. */
s32 ssl3_handshake_mac(SslConnection *ssl, s32 md_ctx, char *sender, s32 sender_len, char *out) {
    char inner[0x20];
    s32 sp20;
    s32 sp24;
    s32 n;
    s32 pad_len;

    if (EVP_MD_CTX_copy(ssl->f128) == 0) {
        return 0;
    }
    n = func_0051A6E8(ssl->f128);
    pad_len = (0x30 / n) * n;
    if (sender != NULL) {
        evp_digest_update(ssl->f128, sender, sender_len);
    }
    evp_digest_update(ssl->f128, ssl->fB0->master_key, ssl->fB0->master_key_length);
    evp_digest_update(ssl->f128, ssl3_pad_1, pad_len);
    evp_digest_final(ssl->f128, inner, &sp20);
    evp_digest_init(ssl->f128, func_00540E60(ssl->f128));
    evp_digest_update(ssl->f128, ssl->fB0->master_key, ssl->fB0->master_key_length);
    evp_digest_update(ssl->f128, ssl3_pad_2, pad_len);
    evp_digest_update(ssl->f128, inner, sp20);
    evp_digest_final(ssl->f128, out, &sp24);
    return sp24;
}
