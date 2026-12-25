#include "common.h"

extern void func_L00_006BB8E8(s32);
extern void func_L00_006EF5C0(void *, u32, s32, s32);
extern s32 func_L01_004F3128(void *, s32, s32);

typedef struct {
    u8 pad0[0x2B8];
    s32 f2B8;
    s32 f2BC;
    u8 pad2C0[0x2D8 - 0x2C0];
    s32 f2D8;
    u8 pad2DC[0x2E8 - 0x2DC];
    f32 f2E8;
} Target;

typedef struct {
    u8 pad0[0x8];
    Target *(*find)(s32);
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
void func_L01_004F2F20(Self *moby, WalkerVars *vars) {
    Target *record = vars->vt->find(moby->fB8);
    s32 feet_over;
    s32 i;
    s32 flag;

    if (record == NULL || record->f2E8 <= 0.0f) {
        return;
    }
    feet_over = 0;
    for (i = 0; i < 4; i++) {
        if (func_L01_004F3128(vars, i, 0) != 0) {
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
    if (record->f2B8 != 0) {
        func_L00_006BB8E8(record->f2B8);
    }
    if (record->f2BC != 0) {
        func_L00_006BB8E8(record->f2BC);
    }
    vars->sunk = 1;
    if (flag) {
        func_L00_006EF5C0(record, 0xFFFFFFFF, 0xD, -1);
    }
}
