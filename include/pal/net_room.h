#ifndef RAC4_PAL_NET_ROOM_H
#define RAC4_PAL_NET_ROOM_H

#include "common.h"

typedef struct {
    u32 lookupCount;
    s32 active;
    u8 pad08[8];
    u32 count;
    u32 stride;
    u8 pad18[0x30];
    s32 (*notify)(void *);
    void *f4C;
    u8 pad50[0x28];
    u8 id;
    u8 pad79[3];
    u32 f7C;
    u8 pad80[8];
    u16 *keys;
    u16 *lookup;
    u8 *slots;
} NetRoom;

NetRoom *func_01ED2458(void *);
u16 *func_01ED0BE0__pal(void *, u32);

#endif
