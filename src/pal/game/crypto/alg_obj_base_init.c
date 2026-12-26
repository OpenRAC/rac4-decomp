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

void alg_obj_type_tag(Connection *connection);

/* Initializes the base of an algorithm object: its pool at +4 and the method-release callback at
   +0. */
void alg_obj_base_init(s32 *object, s32 pool)
{
    object[1] = pool;
    object[0] = (s32)alg_obj_type_tag;
}
