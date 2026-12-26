/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u64 ks[0x180 / 8];
} KeySchedule;
typedef struct {
    KeySchedule ks1;
    KeySchedule ks2;
    KeySchedule ks3;
} TripleKey;
typedef struct {
    void *cipher;
    s32 encrypt;
    s32 buf_len;
    u8 oiv[32];
    u8 iv[32];
    u8 buf[32];
    s32 num;
    void *app_data;
    s32 key_len;
    TripleKey *cipher_data;
} CipherContext;
extern long rc2_get_effective_key_bits(u8 *object);
extern s32 evp_cipher_ctx_key_length(void *);
extern void rc2_set_key(void *key, s32 len, u8 *data, s32 bits);

/* Restore the CBC IV in ctx from iv or its saved value. Expand key using the
 * effective bit count or its full length. */
void rc2_init_key(CipherContext *ctx, u8 *key, u8 *iv) {
    u8 *schedule = (u8 *)ctx->cipher_data;
    long bits;
    if (iv != 0) {
        __builtin_memcpy(&ctx->oiv[0], iv, 8);
    }
    __builtin_memcpy(&ctx->iv[0], &ctx->oiv[0], 8);
    if (key != 0) {
        bits = rc2_get_effective_key_bits((u8 *)ctx);
        if (bits == 0) {
            bits = evp_cipher_ctx_key_length(ctx) * 8;
        }
        rc2_set_key(schedule, evp_cipher_ctx_key_length(ctx), key, bits);
    }
}
