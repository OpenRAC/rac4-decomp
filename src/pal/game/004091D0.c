/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_005091E8. */
#include "common.h"

extern s32 func_0040A600(s32);

typedef struct {
    u32 blockSize;
    u8 *buf;
    u32 bufLen;
} S_005091E8;

extern void func_00403330(void *, void *, u32);
struct S_005093A8;
extern s32 func_00409390__pal(struct S_005093A8 *, u8 *, u32 *, u32, u8 *, void *);

typedef struct {
    u8 data[12];
} N;

typedef struct S_005093A8 {
    u32 len;
    u8 pad4[8];
    N mod;
    N exp;
    s32 (*op)(N *, N *, N *, N *, void *);
} S_005093A8;

s32 func_004091D0__pal(S_005091E8 *ctx, u8 *out, u32 *outl, u32 outSize, u8 *in, u32 inl, s32 arg6) {
    u32 done;
    u32 bufLen;
    u32 n;
    s32 r;
    u8 *buf;

    *outl = 0;
    bufLen = ctx->bufLen;
    n = ctx->blockSize;
    if (bufLen + inl < n) {
        func_00403330(ctx->buf + bufLen, in, inl);
        ctx->bufLen += inl;
        return 0;
    }
    if (bufLen != 0) {
        n -= bufLen;
        func_00403330(ctx->buf + bufLen, in, n);
        in += n;
        inl -= n;
        r = func_00409390__pal((struct S_005093A8 *)ctx, out, &done, outSize, ctx->buf, (void *)arg6);
        if (r != 0) {
            return func_0040A600(r);
        }
        outSize -= done;
        out += done;
        *outl += done;
        n = ctx->blockSize;
    }
    if (inl >= n) {
        do {
            r = func_00409390__pal((struct S_005093A8 *)ctx, out, &done, outSize, in, (void *)arg6);
            if (r != 0) {
                return func_0040A600(r);
            }
            outSize -= done;
            inl -= ctx->blockSize;
            in += ctx->blockSize;
            out += done;
            *outl += done;
        } while (inl >= ctx->blockSize);
    }
    buf = ctx->buf;
    ctx->bufLen = inl;
    func_00403330(buf, in, inl);
    return 0;
}
