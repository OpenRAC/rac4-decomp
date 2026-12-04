#ifndef RAC4_PAL_MENU_DISPATCH_H
#define RAC4_PAL_MENU_DISPATCH_H

#include "common.h"

typedef struct {
    s32 f0;
    u8 pad04[4];
    s64 f08;
    u8 pad10[0x18];
} PalMenuDispatchRecord;

PalMenuDispatchRecord *func_L00_004FDF18__pal(u32 index);
PalMenuDispatchRecord *func_L00_004FE770(u32 index);

#endif
