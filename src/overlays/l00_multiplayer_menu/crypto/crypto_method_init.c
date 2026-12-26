#include "common.h"
#include "names/levels.h"

// Set the object's method table to arg1 and call its first method with (arg2, arg3, user_data).

typedef struct CryptoMethodContext CryptoMethodContext;

typedef struct CryptoMethod {
    s32 (*init)(CryptoMethodContext *arg0, s32 arg1, s32 arg2, s32 arg3);
} CryptoMethod;

struct CryptoMethodContext {
    CryptoMethod *method;
};

/* Binds a method table to the context and calls its first entry to initialize it, returning that
   result. */
s32 crypto_method_init(CryptoMethodContext *ctx, CryptoMethod *method, s32 params, s32 options, s32 user_data) {
    ctx->method = method;
    return method->init(ctx, params, options, user_data);
}
