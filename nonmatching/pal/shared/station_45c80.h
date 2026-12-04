#ifndef PAL_STATION_OBJECT_H
#define PAL_STATION_OBJECT_H

#include "common.h"

typedef struct StationActor {
    u8 pad00[0x50];
    u32 flags;
} StationActor;

typedef struct StationVars {
    u8 pad00[0x50];
    u32 flags;
    u8 pad54[0x9C - 0x54];
    s32 f9C;
    u8 padA0[0x348 - 0xA0];
    f32 f348;
    u8 pad34C[0x482 - 0x34C];
    u8 f482;
    u8 pad483[0x5A0 - 0x483];
    f32 position[4];
    u8 pad5B0[0x5F0 - 0x5B0];
    StationActor *actor;
    u8 pad5F4[0x608 - 0x5F4];
    s16 f608;
    u8 pad60A[2];
    s16 eventCount;
    u8 pad60E[6];
    u8 f614;
    u8 f615;
    u8 pad616[2];
    u8 f618;
    u8 pad619[7];
    union {
        s32 value;
        s16 index;
    } sound;
} StationVars;

typedef struct StationObject {
    u8 pad00[0x10];
    f32 position[4];
    u8 pad20[0x67 - 0x20];
    u8 state;
    u8 pad68[0xAC - 0x68];
    StationVars *vars;
} StationObject;

void func_L01_005B0178(void *object, f32 x, f32 y, f32 z);
void func_00474368(void *object, u8 state, s32 type);

#endif
