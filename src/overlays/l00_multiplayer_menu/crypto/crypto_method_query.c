#include "common.h"
#include "names/levels.h"

// Call method +0x18 of the object's table.

typedef struct CryptoMethodContext CryptoMethodContext;

typedef struct CryptoMethod {
    char _p0[0x18];
    s32 (*get_param)(CryptoMethodContext *arg0, s32 command, s32 id, s32 record);
} CryptoMethod;

struct CryptoMethodContext {
    CryptoMethod *method;
};

/* Calls the method's query slot on the context. */
s32 crypto_method_query(CryptoMethodContext *ctx, s32 command, s32 id, s32 record) {
    return ctx->method->get_param(ctx, command, id, record);
}
