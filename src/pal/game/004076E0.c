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

extern s32 func_003FE588(Channel *, void (*)(Connection *));
extern s32 func_00408998(Channel *, s32, s32, s32, s32);
void func_00407B00__pal(Connection *connection);

s32 func_004076E0__pal(Channel *channel, s32 arg1, s32 arg2, s32 arg3)
{
    s32 result;
    s32 *record;

    result = func_003FE588(channel, func_00407B00__pal);
    if (result != 0) {
        return result;
    }
    channel->f28->f8 = NULL;
    result = channel->f28->fC->f8(channel->f28, arg1, arg2, arg3);
    if (result != 0) {
        return result;
    }
    record = (s32 *)channel->f28->f8;
    if (record != NULL) {
        result = func_00408998(channel, record[1], 1, record[0], arg2);
        if (result != 0) {
            return result;
        }
    }
    channel->f2C |= 1;
    return 0;
}
