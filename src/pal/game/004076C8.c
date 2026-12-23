/* cflags: @ee296 -O2 -G0 */
#include "common.h"

// Methods of a menu channel. A channel (Channel) has its connection at +0x28 and state flags at
// +0x2C; the connection's operations are at its +0xC. The (method, channel, value) handlers
// reserve a record with func_003FE8B0, fill it and pass it on with func_003FE6F0.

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

void func_00407B00__pal(Connection *connection);

void func_004076C8__pal(s32 *out, s32 value)
{
    out[1] = value;
    out[0] = (s32)func_00407B00__pal;
}
