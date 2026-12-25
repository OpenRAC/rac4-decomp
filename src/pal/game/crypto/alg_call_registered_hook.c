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
    void *f30;
    char f34[8];
};

typedef struct {
    char _p0[0x14];
    char f14[0x14];
    AlgMethod *method;
    s32 flags;
} AlgContext;

typedef struct {
    s32 f0;
    s32 (*f4)(AlgMethod *, s32, s32);
} Handler;

extern char D_003CD0B8[];
extern s32 func_003FE788__pal(void *, void *, s32);

/* Calls the hook registered under D_003CD0B8 with the context method, the hook's object and
   value. Returns 0x203 when flag 8 is clear. */
s32 alg_call_registered_hook(s32 method, AlgContext *context, s32 value)
{
    Handler *hook;
    s32 result;

    if (!(context->flags & 8)) {
        return 0x203;
    }
    result = func_003FE788__pal(context, &hook, (s32)D_003CD0B8);
    if (result != 0) {
        return result;
    }
    return hook->f4(context->method, hook->f0, value);
}
