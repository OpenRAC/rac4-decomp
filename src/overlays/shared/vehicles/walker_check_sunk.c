#include "common.h"
#include "names/levels.h"

extern void func_L00_006BB8E8(s32);
extern void func_L00_006EF5C0(void *, u32, s32, s32);
extern s32 walker_foot_above_deep_surface(void *, s32, s32);

typedef struct {
    u8 pad0[0x2B8];
    s32 driver;
    s32 passenger;
    u8 pad2C0[0x2D8 - 0x2C0];
    s32 f2D8;
    u8 pad2DC[0x2E8 - 0x2DC];
    f32 health;
} Vehicle;

typedef struct {
    u8 pad0[0x8];
    Vehicle *(*find)(s32);
} FinderVt;

typedef struct {
    u8 pad0[0x40];
    u8 sunk;
    u8 pad41[0x4C - 0x41];
    FinderVt *vt;
} WalkerVars;

typedef struct {
    u8 pad0[0xB8];
    s32 fB8;
} Self;

/* When at least three of a walker's four feet are over deep surface and its health is above
   zero, flags the walker as sunk and releases two handles held by the looked-up record. */
void walker_check_sunk(Self *moby, WalkerVars *vars) {
    Vehicle *record = vars->vt->find(moby->fB8);
    s32 feet_over;
    s32 i;
    s32 flag;

    if (record == NULL || record->health <= 0.0f) {
        return;
    }
    feet_over = 0;
    for (i = 0; i < 4; i++) {
        if (walker_foot_above_deep_surface(vars, i, 0) != 0) {
            feet_over++;
        }
    }
    if (feet_over < 3) {
        return;
    }
    if (record->f2D8 & 4) {
        flag = 1;
    } else {
        flag = 0;
    }
    if (record->driver != 0) {
        func_L00_006BB8E8(record->driver);
    }
    if (record->passenger != 0) {
        func_L00_006BB8E8(record->passenger);
    }
    vars->sunk = 1;
    if (flag) {
        func_L00_006EF5C0(record, 0xFFFFFFFF, 0xD, -1);
    }
}
