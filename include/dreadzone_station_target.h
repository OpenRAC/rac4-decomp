#ifndef DREADZONE_STATION_TARGET_H
#define DREADZONE_STATION_TARGET_H

#include "common.h"

typedef struct {
    u8 pad00[0x50];
    f32 value;
    s32 capacity;
} DreadzoneTargetVars;

typedef struct {
    u8 pad00[0x20];
    u8 mode;
    u8 pad21[0xAC - 0x21];
    DreadzoneTargetVars *data;
} DreadzoneTarget;

s32 func_L01_004E4E50(DreadzoneTarget *object);

#endif
