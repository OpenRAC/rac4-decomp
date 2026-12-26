/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

// Methods of a menu channel. A channel (Channel) has its connection at +0x28 and state flags at
// +0x2C; the connection's operations are at its +0xC. The (method, channel, value) handlers
// reserve a record with `crypto_pool_alloc`, fill it and pass it on with `entry_list_append`.

typedef struct Connection Connection;

typedef struct {
    void (*release)(Connection *);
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
    Operations *operations;
    char _p10[0x20];
    void *f30;
    char f34[8];
};

typedef struct {
    char _p0[0x14];
    char f14[0x14];
    Connection *connection;
    s32 flags;
} Channel;

extern char D_003CD058[];
extern char D_003CD068[];
extern s32 entry_list_append(void *, s32, void *);
extern s32 entry_list_find(void *, void *, s32);
extern s32 crypto_pool_alloc(void *, void *, s32);
extern s32 pool_alloc_copy(void *, s32 *, s32, s32);

/* Returns 0 at once when the context list already has a D_003CD058 entry. Otherwise copies the
   value described by type into a new 8-byte record, stores it in the D_003CD068 slot, clears
   flag 4 and lists the record under method; 0x203 without that slot. */
s32 alg_register_length_entry(s32 method, Channel *context, s32 *source)
{
    s32 found;
    s32 *slot;
    s32 *record;
    s32 result;

    result = entry_list_find(context, &found, (s32)D_003CD058);
    if (result == 0) {
        return result;
    }
    if (entry_list_find(context, &slot, (s32)D_003CD068) != 0) {
        return 0x203;
    }
    result = crypto_pool_alloc(context, &record, 8);
    if (result != 0) {
        return result;
    }
    record[1] = source[1];
    *slot = (s32)record;
    result = pool_alloc_copy(context, record, source[0], record[1]);
    if (result != 0) {
        return result;
    }
    context->flags &= ~4;
    return entry_list_append(context, method, record);
}
