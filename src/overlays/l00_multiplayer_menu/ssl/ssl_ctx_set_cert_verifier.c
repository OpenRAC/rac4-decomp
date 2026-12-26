#include "common.h"
#include "names/levels.h"

/* Stores the context's certificate verification callback and its argument. */
void ssl_ctx_set_cert_verifier(u8 *ctx, s32 callback, s32 arg) {
    *(s32 *)(ctx + 0x98) = callback;
    *(s32 *)(ctx + 0x9C) = arg;
}
