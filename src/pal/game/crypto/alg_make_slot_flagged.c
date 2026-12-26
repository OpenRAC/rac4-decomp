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

extern Channel *rsa_pad_object_new(s32, void *);

/* Creates a padding object on the context pool and sets its flags to 0xF1. Returns it, or null. */
Channel *alg_make_slot_flagged(s32 method, Channel *context)
{
    Channel *object = rsa_pad_object_new(0, context->pool);
    if (object != NULL) {
        object->flags = 0xF1;
    }
    return object;
}
