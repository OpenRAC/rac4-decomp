#include "common.h"
#include "names/levels.h"

// Call method +0x18 with (0x101, arg2, arg1).

typedef struct Type1 Type1;

typedef struct Type2 {
    char _p0[0x18];
    void (*f18)(Type1 *arg0, s32 arg1, s32 arg2, s32 arg3);
} Type2;

struct Type1 {
    Type2 *f0;
};

/* Queries parameter id of the context into record, using command 0x101. */
void crypto_method_get_param(Type1 *ctx, s32 record, s32 id) {
    ctx->f0->f18(ctx, 0x101, id, record);
}
