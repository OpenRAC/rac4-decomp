#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    f32 x10;
    f32 x14;
} Sub50;

typedef struct {
    u8 pad0[0x1A];
    s16 x1A;
    s16 x1C;
    u8 pad1E[0x26];
    f32 x44;
} Sub310;

typedef struct {
    f32 x0;
    s32 x4;
    u8 x8[4];
    u8 pad0C[8];
    f32 x14;
    u8 pad18[0x14];
    s16 x2C;
    u8 pad2E[2];
    u8 x30;
    u8 pad31;
    u8 x32;
    u8 pad33[3];
    u8 x36;
    u8 pad37[5];
    u8 x3C;
    u8 x3D;
} Sub280;

typedef struct {
    u8 pad0[4];
    f32 x4;
    s32 x8;
} Sub3F0;

extern u8 D_0039E6C8[];
extern s32 current_level;
extern s32 current_mission;

extern s32 func_00472E40(s32);
extern void func_00484A60(u8 *);
extern void func_00489328(u8 *, f32, f32, f32, f32);
extern void func_00489398(u8 *, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_00489438(u8 *, f32, f32, f32);
extern void func_00484EB0(u8 *, void *, s32);
extern void func_L01_005B4F98(u8 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_005BF430(u8 *, void *, s32, f32, f32);
extern void func_L01_0056CA60(u8 *);
extern void func_L01_004B4870(u8 *);
extern void func_L01_004B47F0(u8 *, s32);

/* Sets up a new trooper: collision and movement parameters, animation sets, health, joints and
   its starting state. It flips mode flag 0x8000 on about half of them. */
void func_L01_004B3F88(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    Sub50 *motion;
    Sub310 *s310;
    Sub280 *health;
    Sub3F0 *s3F0;
    s32 i;

    if (func_00472E40(2) != 0) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    func_00484A60(moby);
    func_00489328(moby, 1.25f, 0.5f, 1.0f, 2.0f);
    func_00489398(moby, 0.00240000011f, 0.00240000011f, 0.0600000024f, 0.120000005f, 0.0400000028f, 0.0900000036f, 0.220000014f);
    func_00489438(moby, 0.00376991136f, 0.00376991136f, 0.188495576f);
    motion = (Sub50 *)(vars + 0x50);
    motion->x10 = 0.5f;
    motion->x14 = 0.5f;
    *(s32 *)(vars + 0x50) |= 2;
    func_00484EB0(moby, D_0039E6C8, 0);
    s310 = (Sub310 *)(vars + 0x310);
    s310->x1C = 3;
    s310->x1A = 7;
    s310->x44 = 2.25f;
    vars[0x218] = 1;
    health = (Sub280 *)(vars + 0x280);
    health->x2C = 8;
    health->x30 = 20;
    health->x32 = 14;
    health->x14 = 2.0f;
    health->x3C = 1;
    health->x3D = 2;
    health->x36 = 0;
    if (health->x4 < 2) {
        health->x4 = 200;
        *(f32 *)(vars + 0x280) = (f32)*(s32 *)(vars + 0x284);
    }
    for (i = 0; i < 3; i++) {
        if (health->x8[i] < 2) {
            health->x8[i] = 1;
        }
    }
    func_L01_005B4F98(moby, 0x18, 8, 2, 0x1F, 0xFFFF, 0xFFFF, -1, 0x29);
    func_L01_005BF430(moby, moby + 0x10, 0x8000, 1.0f, 4.0f);
    s3F0 = (Sub3F0 *)(vars + 0x3F0);
    s3F0->x4 = 6.25f;
    s3F0->x8 |= 4;
    *(u16 *)(moby + 0x36) |= 0x10;
    func_L01_0056CA60(vars + 0x438);
    if (vars[0x458] != 0 && vars[0x459] != 0) {
        func_L01_004B4870(moby);
    } else {
        func_L01_004B47F0(moby, 1);
    }
    if (current_level == 1 || current_level == 0x15) {
        if (current_mission == 0x14) {
            *(s16 *)(moby + 0x32) = 0x100;
        }
    }
}
