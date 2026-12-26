#include "common.h"
#include "names/levels.h"

// Call method +0x18 with (0x101, arg2, arg1).

typedef struct CryptoMethodContext CryptoMethodContext;

typedef struct CryptoMethod {
    char _p0[0x18];
    s32 (*get_param)(CryptoMethodContext *arg0, s32 arg1, s32 arg2, s32 arg3);
} CryptoMethod;

struct CryptoMethodContext {
    CryptoMethod *method;
};

/* Queries parameter id of the context into record, using command 0x101. */
s32 crypto_method_get_param(CryptoMethodContext *ctx, s32 record, s32 id) {
    return ctx->method->get_param(ctx, 0x101, id, record);
}
