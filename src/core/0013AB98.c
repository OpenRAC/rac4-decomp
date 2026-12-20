/* cflags: @ee29 -O2 -G0 */
/* Ordinary local memory-card request. Source layout adapted from OpenRAC PAL src/pal/core/0013AB98.c at 3181de05. */
#include "common.h"
extern s32 func_0012A718(void *, s32, u32, const void *, s32, void *, s32, void (*)(void *), void *);

typedef struct Client {
    u8 prefix[0x24];
    u32 remoteServer;
} Client;

extern Client D_001AD880;
extern s32 D_001AD900[];
extern s32 D_001AEE40[];
extern s32 D_00167BFC[];
extern s32 D_00167BF8[];
extern s32 func_00126BF0(s32 semaphore);
extern s32 func_00126BC0(s32 semaphore);
extern void func_0013A148(void *argument);

s32 func_0013AB98(s32 port, s32 slot)
{
    if (D_001AD880.remoteServer == 0) {
        return -100;
    }
    if (func_00126BF0(D_00167BFC[0]) < 0) {
        return -200;
    }
    D_001AD900[1] = port;
    D_001AD900[2] = slot;
    if (func_0012A718(&D_001AD880, 16, 1, D_001AD900, 0x30,
                      D_001AEE40, 4, func_0013A148, 0) != 0) {
        func_00126BC0(D_00167BFC[0]);
        return -91;
    }
    D_00167BF8[0] = 16;
    return 0;
}
