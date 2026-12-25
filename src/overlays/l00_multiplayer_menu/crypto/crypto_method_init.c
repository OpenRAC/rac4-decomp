#include "common.h"
#include "names/levels.h"

// Set the object's method table to arg1 and call its first method with (arg2, arg3, user_data).

typedef struct Type1 Type1;

typedef struct Type2 {
    s32 (*f0)(Type1 *arg0, s32 arg1, s32 arg2, s32 arg3);
} Type2;

struct Type1 {
    Type2 *f0;
};

/* Binds a method table to the context and calls its first entry to initialize it, returning that
   result. */
s32 crypto_method_init(Type1 *ctx, Type2 *method, s32 params, s32 options, s32 user_data) {
    ctx->f0 = method;
    return method->f0(ctx, params, options, user_data);
}
