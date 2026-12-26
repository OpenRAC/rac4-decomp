/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    u64 *d;
    s32 top;
    s32 pad[6];
} BigNum;

typedef struct {
    s32 f0;
    s32 flags;
    s32 f8;
    BigNum prime;
    u8 pad[0x48 - 0x2C];
    u8 private_key[0x1C];
    s32 montgomery;
} DhState;

typedef struct {
    s32 f0;
    s32 f4;
    DhState *state;
} DhMethodCtx;

extern void libc_memset(void *, s32, s32);
extern void func_00538180(BigNum *);
extern s32 bn_num_bits(BigNum *);
extern void bn_free(void *);
extern void *bn_ctx_new(void);
extern void bn_ctx_free(void *);
extern void *bn_bin2bn(unsigned char *s, int len, void *ret);
extern s32 BN_bn2bin(BigNum *, unsigned char *);
extern s32 bn_mod_exp_dispatch(s32, BigNum *, BigNum *, BigNum *, s32, void *);

/* Computes the DH shared secret from the peer's big-endian public value, left-padded with zeros
   to the prime's size, and stores its length. Returns 0, or an error code (2 wrong command, 3
   key not ready, 4 buffer too small, 5 peer value 0 or 1). */
s32 dh_method_agree(DhMethodCtx *method_ctx, s32 command, unsigned char *out, s32 *out_len, u32 capacity, unsigned char *peer, s32 peer_len) {
    BigNum a;
    BigNum b;
    DhState *dh;
    void *ctx;
    u32 size;
    s32 j;
    s32 ret = 1;

    if (command != 6) {
        return 2;
    }
    ctx = bn_ctx_new();
    if (ctx == 0) {
        return 1;
    }
    func_00538180(&a);
    func_00538180(&b);
    dh = method_ctx->state;
    if ((dh->flags & 5) != 5) {
        ret = 3;
        goto end;
    }
    size = (bn_num_bits(&dh->prime) + 7) / 8;
    if (capacity < size) {
        ret = 4;
        goto end;
    }
    bn_bin2bn(peer, peer_len, &a);
    if (a.top == 0 || (a.top == 1 && a.d[0] == 0) || (a.top == 1 && a.d[0] == 1)) {
        ret = 5;
        goto end;
    }
    ret = bn_mod_exp_dispatch(dh->montgomery, &b, &a, (BigNum *)dh->private_key, 0, ctx);
    if (ret != 0) goto end;
    j = size - (bn_num_bits(&b) + 7) / 8;
    if (j != 0) {
        libc_memset(out, 0, j);
    }
    *out_len = BN_bn2bin(&b, out + j) + j;
end:
    if (ctx != 0) {
        bn_ctx_free(ctx);
    }
    bn_free(&a);
    bn_free(&b);
    return ret;
}
