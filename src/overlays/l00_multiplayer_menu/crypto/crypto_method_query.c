#include "common.h"
#include "names/levels.h"

// Call method +0x18 of the object's table.

typedef struct CryptoMethodContext CryptoMethodContext;

typedef struct CryptoMethod {
    char _p0[0x18];
    void (*get_param)(CryptoMethodContext *arg0);
} CryptoMethod;

struct CryptoMethodContext {
    CryptoMethod *method;
};

/* Calls the method's query slot on the context; further arguments pass through to it. */
void crypto_method_query(CryptoMethodContext *ctx) {
    ctx->method->get_param(ctx);
}
