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
    u8 padA0[0x5F0 - 0xA0];
    StationActor *actor;
    u8 pad5F4[0x60C - 0x5F4];
    s16 eventCount;
    u8 pad60E[0x615 - 0x60E];
    u8 f615;
    u8 pad616[2];
    u8 f618;
    u8 pad619[0x620 - 0x619];
    union {
        s32 value;
        s16 index;
    } sound;
} StationVars;

typedef struct StationObject {
    u8 pad00[0x67];
    u8 state;
    u8 pad68[0xAC - 0x68];
    StationVars *vars;
} StationObject;

#endif
