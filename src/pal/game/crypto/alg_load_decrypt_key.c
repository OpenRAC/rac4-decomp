/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

// Methods of a menu channel. A channel (Channel) has its connection at +0x28 and state flags at
// +0x2C; the connection's operations are at its +0xC. The (method, channel, value) handlers
// reserve a record with `crypto_pool_alloc`, fill it and pass it on with `entry_list_append`.

typedef struct AlgMethod AlgMethod;

typedef struct {
    void (*release)(AlgMethod *);
    char _p4[4];
    s32 (*load_encrypt_key)(AlgMethod *, s32, s32, s32);
    s32 (*load_decrypt_key)(AlgMethod *, s32, s32, s32);
    s32 (*f10)(AlgMethod *, s32, s32, s32, s32, s32, s32, s32);
    s32 (*f14)(AlgMethod *, s32, s32, s32, s32, s32, s32, s32);
    s32 (*f18)(AlgMethod *, s32, s32, s32, s32, s32);
    s32 (*f1C)(AlgMethod *, s32, s32, s32, s32, s32);
} Operations;

struct AlgMethod {
    char _p0[8];
    AlgMethod *reply; /* reply of the last operation: two words, read as s32 */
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

extern s32 crypto_ctx_check_method(AlgContext *, void (*)(AlgMethod *));
extern s32 alg_register_matching_item(AlgContext *, s32, s32, s32, s32);
void alg_obj_type_tag(AlgMethod *connection);

/* Initializes the context through the method at +0xC, records any parameter it returns in the
   list, and sets flag 1. Returns 0 or an error. */
s32 alg_load_decrypt_key(AlgContext *context, s32 key, s32 list, s32 argument)
{
    s32 result;
    s32 *record;

    result = crypto_ctx_check_method(context, alg_obj_type_tag);
    if (result != 0) {
        return result;
    }
    context->method->reply = NULL;
    result = context->method->operations->load_decrypt_key(context->method, key, list, argument);
    if (result != 0) {
        return result;
    }
    record = (s32 *)context->method->reply;
    if (record != NULL) {
        result = alg_register_matching_item(context, record[1], 0, record[0], list);
        if (result != 0) {
            return result;
        }
    }
    context->flags |= 1;
    return 0;
}
