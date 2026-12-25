/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

extern void func_L00_00710C48(u8 *);
extern s32 rand_below(s32);
extern void func_00484098(u8 *);
extern s32 func_00488870(u8 *, f32, f32, f32, f32);
extern s32 func_004888E0(u8 *, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_00488980(u8 *, f32, f32, f32);
extern void func_004844E0(u8 *, u64 *, u64 *);
extern void func_L01_00569EA0(void *);
extern void func_L01_004B6BA8(u8 *);
extern void func_L01_004B6AF0(u8 *, s32);
extern u64 D_0039E988[];
extern s32 current_level;
extern s32 current_mission;

/* Sets up a new hover drone: collision and movement parameters scaled by its size, animation
   sets, health (split in two halves when not given) and its starting state. */
void func_L01_004B63D0(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *motion, *p310, *health, *p200, *p3F0, *p438, *health_slots, *types;
    s32 old_max_health, max_health, has_type_9, i;
    f32 ratio, radius;

    func_L00_00710C48(moby);
    if (rand_below(2)) *(u16 *)(moby + 0x34) |= 0x8000;
    *(f32 *)(vars + 0x5FC) = *(f32 *)(moby + 0x70) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    func_00484098(moby);
    func_00488870(moby, *(f32 *)(vars + 0x5FC) * 3.0f, 1.0f, 2.0f, 6.0f);
    func_004888E0(moby, 0.016666668f, 0.016666668f, 0.10000001f, 0.5f, 0.10000001f, 0.10000001f, 0.0f);
    func_00488980(moby, 0.0069813174f, 0.0069813174f, 0.41887906f);
    motion = vars + 0x50;
    *(f32 *)(motion + 0x10) = 0.5f;
    *(f32 *)(motion + 0x14) = 0.5f;
    *(s32 *)(vars + 0x50) = (*(s32 *)(vars + 0x50) | 0x102) & ~0x40;
    func_004844E0(moby, D_0039E988, NULL);
    p310 = vars + 0x310;
    *(s16 *)(p310 + 0x1C) = 3;
    if (vars[0x617]) {
        *(s16 *)(p310 + 0x1A) = 1;
    } else {
        *(s16 *)(p310 + 0x1A) = 7;
    }
    *(f32 *)(p310 + 0x44) = *(f32 *)(vars + 0x5FC) * 8.0f;
    health = vars + 0x280;
    *(s16 *)(health + 0x2C) = 8;
    health[0x30] = 20;
    health[0x32] = 48;
    health[0x3C] = 1;
    health[0x36] = 0;

    old_max_health = *(s32 *)(health + 4);
    if (*(s16 *)(vars + 0x608) != -1) {
        if (*(s16 *)(vars + 0x60A) == -1) *(s16 *)(vars + 0x60A) = *(s16 *)(vars + 0x608);
        *(s32 *)(vars + 0x284) = *(s16 *)(vars + 0x608) + *(s16 *)(vars + 0x60A);
    } else if (*(s16 *)(vars + 0x60A) != -1) {
        *(s32 *)(vars + 0x284) = *(s16 *)(vars + 0x60A);
    } else {
        if (old_max_health < 2) *(s32 *)(health + 4) = 100;
        *(s16 *)(vars + 0x608) = *(s32 *)(vars + 0x284) >> 1;
        *(s16 *)(vars + 0x60A) = *(s32 *)(vars + 0x284) - *(s16 *)(vars + 0x608);
    }

    max_health = *(s32 *)(health + 4);
    has_type_9 = 0;
    i = 0;
    health_slots = health + 8;
    p200 = vars + 0x200;
    p3F0 = vars + 0x3F0;
    p438 = vars + 0x438;
    types = vars + 0x47C;
    for (; i < 6; i++) {
        if (types[i] == 9) has_type_9 = 1;
    }
    if (old_max_health != max_health && has_type_9) {
        ratio = (f32)max_health / (f32)old_max_health;
        *(u16 *)(moby + 0xB6) *= ratio;
        *(s16 *)(moby + 0xB4) *= ratio;
    }

    *(f32 *)health = (f32)*(s32 *)(vars + 0x284);
    for (i = 0; i < 3; i++) {
        if (health_slots[i] < 2) health_slots[i] = 1;
    }

    p200[0x18] = 2;
    radius = *(f32 *)(vars + 0x5FC) * 4.0f;
    *(f32 *)(p3F0 + 4) = radius * radius;
    *(u32 *)(p3F0 + 8) |= 4;
    *(u16 *)(moby + 0x36) |= 0x10;
    func_L01_00569EA0(p438);
    if (vars[0x458] && vars[0x459]) func_L01_004B6BA8(moby);
    else func_L01_004B6AF0(moby, 1);
    if ((current_level == 1 || current_level == 21) && current_mission == 20)
        *(u16 *)(moby + 0x32) = 0x100;
}
