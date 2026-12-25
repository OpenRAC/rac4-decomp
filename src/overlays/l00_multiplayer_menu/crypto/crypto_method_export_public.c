#include "common.h"
#include "names/levels.h"

typedef struct Type2 {
    char pad[0x10];
    s32 (*f10)(void *, s32, s32, s32, s32, s32);
} Type2;
typedef struct Type1 {
    Type2 *f0;
} Type1;

/* Sends command 8 to the context's method to export its public value. */
s32 crypto_method_export_public(Type1 *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return ctx->f0->f10(ctx, 8, arg1, arg2, arg3, arg4);
}
