#include "common.h"
#include "names/levels.h"

// Call method +0x8 with (5, 0, arg1).

typedef struct Type1 Type1;

typedef struct Type2 {
    char _p0[0x8];
    void (*f8)(Type1 *arg0, s32 arg1, s32 arg2, s32 arg3);
} Type2;

struct Type1 {
    Type2 *f0;
};

/* Calls the method's slot 2 with command 5 and the given flags to generate a key. */
void crypto_method_generate_key(Type1 *ctx, s32 flags) {
    ctx->f0->f8(ctx, 5, 0, flags);
}
