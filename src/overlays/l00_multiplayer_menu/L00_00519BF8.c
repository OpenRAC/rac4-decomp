/* cflags: @ee29 -O2 -G0 */
#include "common.h"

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
extern long func_L00_0051A738(u8 *object);
extern s32 func_L00_0051A718(void *);
extern void func_L00_00525868(void *key, s32 len, u8 *data, s32 bits);

/* Restore the CBC IV in ctx from iv or its saved value. Expand key using the
 * effective bit count or its full length. */
void func_L00_00519BF8(CipherContext *ctx, u8 *key, u8 *iv) {
    u8 *schedule = (u8 *)ctx->cipher_data;
    long bits;
    if (iv != 0) {
        __builtin_memcpy(&ctx->oiv[0], iv, 8);
    }
    __builtin_memcpy(&ctx->iv[0], &ctx->oiv[0], 8);
    if (key != 0) {
        bits = func_L00_0051A738((u8 *)ctx);
        if (bits == 0) {
            bits = func_L00_0051A718(ctx) * 8;
        }
        func_L00_00525868(schedule, func_L00_0051A718(ctx), key, bits);
    }
}
