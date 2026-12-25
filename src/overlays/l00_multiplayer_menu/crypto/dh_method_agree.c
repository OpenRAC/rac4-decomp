/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    u64 *d;
    s32 top;
    s32 pad[6];
} Type2;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    Type2 fC;
    u8 pad[0x48 - 0x2C];
    u8 f48[0x1C];
    s32 f64;
} Type3;

typedef struct {
    s32 f0;
    s32 f4;
    Type3 *f8;
} Type5;

extern void libc_memset(void *, s32, s32);
extern void func_00538180(Type2 *);
extern s32 bn_num_bits(Type2 *);
extern void bn_free(void *);
extern void *bn_ctx_new(void);
extern void bn_ctx_free(void *);
extern void *bn_bin2bn(unsigned char *s, int len, void *ret);
extern s32 func_L00_005386D0(Type2 *, unsigned char *);
extern s32 bn_mod_exp_dispatch(s32, Type2 *, Type2 *, Type2 *, s32, void *);

/* Computes the DH shared secret from the peer's big-endian public value, left-padded with zeros
   to the prime's size, and stores its length. Returns 0, or an error code (2 wrong command, 3
   key not ready, 4 buffer too small, 5 peer value 0 or 1). */
s32 dh_method_agree(Type5 *method_ctx, s32 command, unsigned char *out, s32 *out_len, u32 capacity, unsigned char *peer, s32 peer_len) {
    Type2 a;
    Type2 b;
    Type3 *dh;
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
    dh = method_ctx->f8;
    if ((dh->f4 & 5) != 5) {
        ret = 3;
        goto end;
    }
    size = (bn_num_bits(&dh->fC) + 7) / 8;
    if (capacity < size) {
        ret = 4;
        goto end;
    }
    bn_bin2bn(peer, peer_len, &a);
    if (a.top == 0 || (a.top == 1 && a.d[0] == 0) || (a.top == 1 && a.d[0] == 1)) {
        ret = 5;
        goto end;
    }
    ret = bn_mod_exp_dispatch(dh->f64, &b, &a, (Type2 *)dh->f48, 0, ctx);
    if (ret != 0) goto end;
    j = size - (bn_num_bits(&b) + 7) / 8;
    if (j != 0) {
        libc_memset(out, 0, j);
    }
    *out_len = func_L00_005386D0(&b, out + j) + j;
end:
    if (ctx != 0) {
        bn_ctx_free(ctx);
    }
    bn_free(&a);
    bn_free(&b);
    return ret;
}
