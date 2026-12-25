/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct BignumContext BignumContext;
struct BignumContext {
    s32 depth;
    char _p4[0x104];
    s32 flags;
};

void libc_memset(void *, s32, s32);

/* Zeroes a temporary bignum pool and resets its depth and flags. */
void bn_ctx_init(BignumContext *ctx) {
    libc_memset(ctx, 0, 0x110);
    ctx->depth = 0;
    ctx->flags = 0;
}
