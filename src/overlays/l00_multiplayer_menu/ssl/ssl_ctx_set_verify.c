/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C47D0). */
typedef struct {
    u8 _p0[0x18];
    void *f18;
    u8 _p1c[0xAC - 0x1C];
    s32 fAC;
    s32 fB0;
} Type2;

extern void func_L00_004F7F20(void *, s32);

/* Stores the context's verify mode and callback, and passes the callback to its certificate
   store when there is one. */
void ssl_ctx_set_verify(Type2 *ctx, s32 mode, s32 callback) {
    ctx->fAC = mode;
    ctx->fB0 = callback;
    if (ctx->f18 != 0) {
        func_L00_004F7F20(ctx->f18, callback);
    }
}
