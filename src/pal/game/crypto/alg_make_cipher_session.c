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

extern char D_003CBBB0[];
extern s32 entry_list_find(void *, void *, s32);
extern s32 cipher_session_new(s32, void *, s32, s32, char *, s32, s32, s32);

/* Creates a cipher session from the entry listed under method, using chaining mode 3 and padding
   mode 0. Returns null when the entry is missing. */
s32 alg_make_cipher_session(s32 method, Channel *context)
{
    s32 provider;

    if (entry_list_find(context, &provider, method) != 0) {
        return 0;
    }
    return cipher_session_new(0, context->pool, method, 0, D_003CBBB0, provider, 0, 3);
}
