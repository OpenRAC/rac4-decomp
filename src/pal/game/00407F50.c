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

extern char D_003CD058[];
extern char D_003CD068[];
extern s32 func_003FE6F0(void *, s32, void *);
extern s32 func_003FE788__pal(void *, void *, s32);
extern s32 func_003FE8B0(void *, void *, s32);
extern s32 func_003FE928(void *, s32 *, s32, s32);

s32 func_00407F50__pal(s32 method, Channel *channel, s32 *type)
{
    s32 found;
    s32 *slot;
    s32 *record;
    s32 result;

    result = func_003FE788__pal(channel, &found, (s32)D_003CD058);
    if (result == 0) {
        return result;
    }
    if (func_003FE788__pal(channel, &slot, (s32)D_003CD068) != 0) {
        return 0x203;
    }
    result = func_003FE8B0(channel, &record, 8);
    if (result != 0) {
        return result;
    }
    record[1] = type[1];
    *slot = (s32)record;
    result = func_003FE928(channel, record, type[0], record[1]);
    if (result != 0) {
        return result;
    }
    channel->f2C &= ~4;
    return func_003FE6F0(channel, method, record);
}
