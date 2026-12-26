#include "common.h"
#include "names/levels.h"

typedef struct CryptoMethod {
    char pad[0x10];
    s32 (*export_public)(void *, s32, s32, s32, s32, s32);
} CryptoMethod;
typedef struct CryptoMethodContext {
    CryptoMethod *method;
} CryptoMethodContext;

/* Sends command 8 to the context's method to export its public value. */
s32 crypto_method_export_public(CryptoMethodContext *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return ctx->method->export_public(ctx, 8, arg1, arg2, arg3, arg4);
}
