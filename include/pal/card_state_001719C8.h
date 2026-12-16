#ifndef RAC4_PAL_CARD_STATE_001719C8_H
#define RAC4_PAL_CARD_STATE_001719C8_H

#include "common.h"

typedef struct {
    u8 pad00[8];
    s32 f08;
    u8 pad0C[4];
    s32 f10;
    u8 pad14[0x1B0 - 0x14];
    s32 selectedRecord;
    u8 pad1B4[0x10];
    s32 f1C4;
    s32 f1C8;
    s32 f1CC;
    s32 f1D0;
    s32 f1D4;
    u8 pad1D8[0x1E4 - 0x1D8];
    s32 f1E4;
} PalCardState;

extern PalCardState D_001719C8[];

#endif
