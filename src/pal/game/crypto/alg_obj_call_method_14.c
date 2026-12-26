/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

// Methods of a menu channel. A channel (Channel) has its connection at +0x28 and state flags at
// +0x2C; the connection's operations are at its +0xC. The (method, channel, value) handlers
// reserve a record with `crypto_pool_alloc`, fill it and pass it on with `entry_list_append`.

typedef struct AlgMethod AlgMethod;

typedef struct {
    void (*f0)(AlgMethod *);
    char _p4[4];
    s32 (*f8)(AlgMethod *, s32, s32, s32);
    s32 (*fC)(AlgMethod *, s32, s32, s32);
    s32 (*f10)(AlgMethod *, s32, s32, s32, s32, s32, s32, s32);
    s32 (*decrypt_update)(AlgMethod *, s32, s32, s32, s32, s32, s32, s32);
    s32 (*f18)(AlgMethod *, s32, s32, s32, s32, s32);
    s32 (*f1C)(AlgMethod *, s32, s32, s32, s32, s32);
} Operations;

struct AlgMethod {
    char _p0[8];
    AlgMethod *f8; /* reply of the last operation: two words, read as s32 */
    Operations *operations;
    char _p10[0x20];
    void *f30;
    char f34[8];
};

typedef struct {
    char _p0[0x14];
    char f14[0x14];
    AlgMethod *method;
    s32 flags;
} AlgContext;

extern s32 crypto_ctx_check_ready(AlgContext *, void (*)(AlgMethod *));
void alg_obj_type_tag(AlgMethod *connection);

/* Checks that the context is ready, then calls the algorithm method at +0x14, used for
   decryption updates. Returns the check error or the method's result. */
s32 alg_obj_call_method_14(AlgContext *context, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    s32 result = crypto_ctx_check_ready(context, alg_obj_type_tag);
    if (result == 0) {
        result = context->method->operations->decrypt_update(context->method, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    return result;
}
