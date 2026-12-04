#ifndef RAC4_L41_SPAWN_H
#define RAC4_L41_SPAWN_H

#include "common.h"

typedef unsigned int L41SpawnPosition __attribute__((mode(TI)));

typedef struct {
    s32 entries[16];
    s32 value40;
    f32 value44;
} L41SpawnState;

typedef struct {
    u8 unknown00[0x10];
    L41SpawnPosition position;
    u8 unknown20[0x8C];
    L41SpawnState *state;
} L41SpawnObject;

void func_L41_00445D70(L41SpawnObject *object);

#endif
