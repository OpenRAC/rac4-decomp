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
    s32 (*f14)(AlgMethod *, s32, s32, s32, s32, s32, s32, s32);
    s32 (*f18)(AlgMethod *, s32, s32, s32, s32, s32);
    s32 (*f1C)(AlgMethod *, s32, s32, s32, s32, s32);
} Operations;

struct AlgMethod {
    char _p0[8];
    AlgMethod *f8; /* reply of the last operation: two words, read as s32 */
    Operations *fC;
    char _p10[0x20];
    void *owner;
    char iv[8];
};

typedef struct {
    char _p0[0x14];
    char f14[0x14];
    AlgMethod *method;
    s32 flags;
} AlgContext;

extern void mem_copy_checked(void *, s32, s32);

/* Copies an 8-byte value (probably an IV) into the method state and marks the context as its
   owner. Returns 0x203 when flag 2 of the context is clear. */
s32 alg_set_iv_8(s32 method, AlgContext *context, s32 source)
{
    if (!(context->flags & 2)) {
        return 0x203;
    }
    mem_copy_checked(context->method->iv, source, 8);
    context->method->owner = context;
    return 0;
}
