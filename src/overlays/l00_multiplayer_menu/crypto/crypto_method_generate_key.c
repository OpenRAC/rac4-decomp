#include "common.h"
#include "names/levels.h"

// Call method +0x8 with (5, 0, arg1).

typedef struct CryptoMethodContext CryptoMethodContext;

typedef struct CryptoMethod {
    char _p0[0x8];
    s32 (*generate_key)(CryptoMethodContext *arg0, s32 arg1, s32 arg2, s32 arg3);
} CryptoMethod;

struct CryptoMethodContext {
    CryptoMethod *method;
};

/* Calls the method's slot 2 with command 5 and the given flags to generate a key. */
s32 crypto_method_generate_key(CryptoMethodContext *ctx, s32 flags) {
    return ctx->method->generate_key(ctx, 5, 0, flags);
}
