#ifndef PAL_DIFFICULTY_THRESHOLD_H
#define PAL_DIFFICULTY_THRESHOLD_H

#include "pal/difficulty.h"

typedef struct {
    u8 pad00[0x8C];
    s32 percentage[5];
    s32 scale;
    u8 padA4[4];
    s32 count;
    s32 pending;
    s32 override;
} ThresholdState;

typedef struct {
    u8 pad00[0xAC];
    ThresholdState *state;
} ThresholdObject;

#endif
