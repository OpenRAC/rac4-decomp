#include "common.h"
#include "names/levels.h"

// Call method +0x18 of the object's table.

typedef struct Type1 Type1;

typedef struct Type2 {
    char _p0[0x18];
    void (*f18)(Type1 *arg0);
} Type2;

struct Type1 {
    Type2 *f0;
};

/* Calls the method's query slot on the context; further arguments pass through to it. */
void crypto_method_query(Type1 *ctx) {
    ctx->f0->f18(ctx);
}
