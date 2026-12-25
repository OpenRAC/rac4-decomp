/* cflags: @ee296 -O2 -G0 */
#include "common.h"

s32 func_003FE2C8__pal(void)
{
    return 9;
}

s32 func_003FE2D0__pal(u32 *size, void *unused, const s32 *rounds)
{
    if (*rounds != 20) {
        return 9;
    }
    *size = 196;
    return 0;
}

typedef struct Context Context;
typedef s32 (*Transform)(Context *, u32 *, const u32 *);
struct Context {
    s32 rounds;
    Transform encrypt;
    Transform decrypt;
};

s32 func_003FE3B0__pal(Context *ctx, u32 *out, const u32 *in)
{
    return ctx->encrypt(ctx, out, in);
}

s32 func_003FE3D0__pal(void)
{
    return 9;
}

/* Writes 0x10 to *size_out and returns 0. */
s32 func_003FE3D8__pal(void *context, s32 *size)
{
    *size = 16;
    return 0;
}

s32 func_003FE3E8__pal(u32 *size, void *unused, const s32 *rounds)
{
    if (*rounds != 20) {
        return 9;
    }
    *size = 196;
    return 0;
}

s32 func_003FE4C8__pal(Context *ctx, u32 *out, const u32 *in)
{
    return ctx->decrypt(ctx, out, in);
}

s32 func_003FE4E8__pal(Context *ctx, u32 *out, const u32 *in)
{
    return 9;
}

/* Writes 0x10 to *size_out and returns 0. */
s32 func_003FE4F0__pal(void *context, s32 *size)
{
    *size = 16;
    return 0;
}
