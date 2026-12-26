/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

// Methods of a menu channel. A channel (Channel) has its connection at +0x28 and state flags at
// +0x2C; the connection's operations are at its +0xC. The (method, channel, value) handlers
// reserve a record with `crypto_pool_alloc`, fill it and pass it on with `entry_list_append`.

typedef struct Connection Connection;

typedef struct {
    void (*release)(Connection *);
    char _p4[4];
    s32 (*load_encrypt_key)(Connection *, s32, s32, s32);
    s32 (*load_decrypt_key)(Connection *, s32, s32, s32);
    s32 (*f10)(Connection *, s32, s32, s32, s32, s32, s32, s32);
    s32 (*f14)(Connection *, s32, s32, s32, s32, s32, s32, s32);
    s32 (*f18)(Connection *, s32, s32, s32, s32, s32);
    s32 (*f1C)(Connection *, s32, s32, s32, s32, s32);
} Operations;

struct Connection {
    char _p0[8];
    Connection *reply; /* reply of the last operation: two words, read as s32 */
    Operations *operations;
    char _p10[0x20];
    void *f30;
    char f34[8];
};

typedef struct {
    char _p0[0x14];
    char pool[0x14];
    Connection *method;
    s32 flags;
} Channel;

extern s32 entry_list_find(void *, void *, s32);
extern s32 alg_object_new(s32, void *, s32, s32);

/* Creates an algorithm object from the entry listed under method, or returns null when there is
   none. */
s32 alg_make_slot_by_key(s32 method, Channel *context)
{
    s32 provider;

    if (entry_list_find(context, &provider, method) != 0) {
        return 0;
    }
    return alg_object_new(0, context->pool, method, provider);
}
