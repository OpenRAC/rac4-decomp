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

typedef struct {
    char _p0[0x14];
    char f14[0x14];
    Connection *f28;
    s32 f2C;
} Channel;

typedef struct {
    s32 f0;
    s32 (*f4)(Connection *, s32, s32);
} Handler;

extern char D_003CD0B8[];
extern s32 func_003FE788__pal(void *, void *, s32);

s32 func_004080A0__pal(s32 method, Channel *channel, s32 value)
{
    Handler *handler;
    s32 result;

    if (!(channel->f2C & 8)) {
        return 0x203;
    }
    result = func_003FE788__pal(channel, &handler, (s32)D_003CD0B8);
    if (result != 0) {
        return result;
    }
    return handler->f4(channel->f28, handler->f0, value);
}
