/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Connection Connection;

typedef struct {
    char _p0[0xC];
    s32 (*fC)(Connection *, s32, s32, s32);
} Operations;

struct Connection {
    char _p0[0xC];
    Operations *fC;
};

typedef struct {
    char _p0[0x28];
    Connection *f28;
} Channel;

extern s32 func_003FE5B0(Channel *, void (*)(Connection *));
extern void func_00413BE0__pal(Connection *);

s32 func_00413B50__pal(Channel *channel, s32 arg1, s32 arg2, s32 arg3)
{
    s32 result;

    if (channel == NULL) {
        return 0x21B;
    }
    result = func_003FE5B0(channel, func_00413BE0__pal);
    if (result != 0) {
        return result == 0x202 ? 0x21A : result;
    }
    return channel->f28->fC->fC(channel->f28, arg1, arg2, arg3);
}
