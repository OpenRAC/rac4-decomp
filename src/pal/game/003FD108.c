/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[4];
    s32 f4;
    char _p8[4];
    s32 fC;
    char _p10[8];
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} Info;

typedef struct {
    char _p0[0x14];
    char f14[0x14];
} Channel;

extern s32 func_003FE788__pal(Channel *, Info **, s32);
extern s32 func_004066E8__pal(s32, void *, s32, s32, s32, s32, s32, s32);

s32 func_003FD108__pal(s32 method, Channel *channel)
{
    Info *found;

    if (func_003FE788__pal(channel, &found, method) != 0) {
        return 0;
    }
    return func_004066E8__pal(0, channel->f14, found->f18, found->f4, found->f1C, found->fC, found->f20, found->f24);
}
