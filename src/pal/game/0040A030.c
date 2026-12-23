/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[0xC];
    char *fC;
    char _p10[4];
    s32 f14;
    s32 f18;
    s32 (*f1C)();
    char f20[0xC];
    s32 f2C;
} Channel;

extern char D_003CD390[];
extern void *func_004033B0(s32);
extern void func_004076C8__pal(Channel *, s32);
extern void func_00403210__pal(void *);
extern s32 func_0040A2E8__pal();

Channel *func_0040A030__pal(Channel *channel, s32 arg1, s32 arg2, s32 arg3)
{
    if (channel == NULL) {
        channel = func_004033B0(0x30);
        if (channel == NULL) {
            return NULL;
        }
    }
    func_004076C8__pal(channel, arg1);
    func_00403210__pal(channel->f20);
    channel->f1C = func_0040A2E8__pal;
    channel->fC = D_003CD390;
    channel->f14 = arg2;
    channel->f18 = arg3;
    channel->f2C = 0;
    return channel;
}
