#ifndef RAC4_PAL_MENU_DISPATCH_H
#define RAC4_PAL_MENU_DISPATCH_H

#include "common.h"

typedef struct {
    u8 bytes[0x28];
} PalMenuDispatchRecord;

PalMenuDispatchRecord *func_L00_004FDF18(u32 index);
PalMenuDispatchRecord *func_L00_004FE770(u32 index);

#endif
