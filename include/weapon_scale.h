#ifndef RAC4_WEAPON_SCALE_H
#define RAC4_WEAPON_SCALE_H

#include "common.h"

typedef struct {
    f32 experience_quadratic;
    f32 f4;
    s32 experience_step;
    u32 fC;
} WeaponScale;

extern WeaponScale D_003DE168[];

typedef struct {
    s32 f0;
    s32 value;
    s32 limit;
    u32 fC;
    f32 f10[4];
} __attribute__((packed, aligned(4))) WeaponStatSlot;

extern const WeaponStatSlot D_003DE2A8[];
const WeaponStatSlot *func_00548D68(s32 kind, s32 level);
s32 func_0045CB50(void);

#endif
