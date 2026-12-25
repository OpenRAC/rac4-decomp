/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

// Methods of a menu channel. A channel (Channel) has its connection at +0x28 and state flags at
// +0x2C; the connection's operations are at its +0xC. The (method, channel, value) handlers
// reserve a record with `crypto_pool_alloc`, fill it and pass it on with `entry_list_append`.

typedef struct Connection Connection;

typedef struct {
    void (*f0)(Connection *);
    char _p4[4];
    s32 (*f8)(Connection *, s32, s32, s32);
    s32 (*fC)(Connection *, s32, s32, s32);
    s32 (*f10)(Connection *, s32, s32, s32, s32, s32, s32, s32);
    s32 (*f14)(Connection *, s32, s32, s32, s32, s32, s32, s32);
    s32 (*f18)(Connection *, s32, s32, s32, s32, s32);
    s32 (*f1C)(Connection *, s32, s32, s32, s32, s32);
} Operations;

struct Connection {
    char _p0[8];
    Connection *f8; /* reply of the last operation: two words, read as s32 */
    Operations *fC;
    char _p10[0x20];
    void *f30;
    char f34[8];
};

typedef struct {
    char _p0[0x14];
    char f14[0x14];
    Connection *f28;
    s32 f2C;
} Channel;

extern char D_003CBBB0[];
extern s32 func_003FE788__pal(void *, void *, s32);
extern s32 cipher_session_new(s32, void *, s32, s32, char *, s32, s32, s32);

/* Creates a cipher session from the entry listed under method, using chaining mode 3 and padding
   mode 0. Returns null when the entry is missing. */
s32 alg_make_cipher_session(s32 method, Channel *context)
{
    s32 provider;

    if (func_003FE788__pal(context, &provider, method) != 0) {
        return 0;
    }
    return cipher_session_new(0, context->f14, method, 0, D_003CBBB0, provider, 0, 3);
}
