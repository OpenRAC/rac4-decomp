#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"

extern u8 *func_0046C1F0(s32 classId, s32 privateSize);
extern void func_0047C2F0(void *object, void *owner);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern void func_00484A60(u8 *);
extern void func_00484EB0(u8 *, void *, s32);
extern void func_00489328(u8 *, f32, f32, f32, f32);
extern void func_00489398(u8 *, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_00489438(u8 *, f32, f32, f32);
extern s32 func_0045D348(void);
extern void func_L00_006219C0(f32);
extern void func_L01_004E5570(void *arg0);
extern void func_L01_0056CA60(void *arg0);
extern void func_L01_00595AD0(void *obj, s32 v);
extern void func_L01_005B4F98(u8 *, s32, s32, s32, s32, s32, s32, s32, s32);
s32 D_00222284 = 1;
s32 D_00223C20 = 0;
extern s32 D_0039B7A8[];
extern s32 dark_cathedral_boss_health[];
extern f32 dark_cathedral_boss_damage_scale[];

/* Sets up the boss: spawns and attaches its gun, fills in the motion and aim settings, and sets
   its health and shot damage from the variant. */
void func_L05_004DBB50(u8 *moby) {
    u8 *vars;
    u8 *combat;
    u8 *f410_block;
    u8 *motion;
    u8 *aim;
    u8 *damage;
    u8 *area_data;
    s32 i;
    s32 j;
    s32 combat_flags;
    s32 motion_flags;

    moby[0x30] = 0xFF;
    vars = *(u8 **)(moby + 0xAC);
    *(u8 **)(vars + 0x530) = func_0046C1F0(0x20BC, 0x80);
    combat = vars + 0x280;
    func_0047C2F0(*(u8 **)(vars + 0x530), moby);
    moby_attach_to_joint(moby, *(u8 **)(vars + 0x530), 1, D_00222284);
    func_00484A60(moby);
    func_L01_005B4F98(moby, -1, -1, 5, -1, 0xFFFF, 0xFFFF, -1, -1);
    func_00489328(moby, 1.0f, 1.0f, 2.0f, 6.0f);
    func_00489398(moby, 0.008f, 0.008f, 0.10000001f, 0.20000002f, 0.080000006f, 0.080000006f, 0.22000001f);
    func_00489438(moby, 0.011170108f, 0.011170108f, 0.50265485f);
    motion = vars + 0x50;
    *(f32 *)(motion + 0x14) = 2.0f;
    *(f32 *)(motion + 0x10) = 2.5f;
    motion_flags = *(s32 *)(vars + 0x50);
    motion_flags |= 2;
    motion_flags &= ~8;
    motion_flags &= ~0x10;
    motion_flags |= 0x101;
    *(s32 *)(vars + 0x50) = motion_flags;
    func_00484EB0(moby, D_0039B7A8, 0);
    aim = vars + 0x310;
    *(s16 *)(aim + 0x1C) = 3;
    *(f32 *)(aim + 0x44) = 2.25f;
    *(s16 *)(aim + 0x1A) = 1;
    *(s32 *)(aim + 0x30) = *(s32 *)(vars + 0x534);
    *(f32 *)(aim + 0x34) = 64.0f;
    *(f32 *)(aim + 0x38) = 32.0f;
    *(s16 *)(combat + 0x2C) = 8;
    combat[0x30] = 0x14;
    combat[0x32] = 0xE;
    combat_flags = *(s32 *)(combat + 0x78);
    combat_flags &= ~0x100;
    combat_flags &= ~0x400;
    combat_flags &= ~0x20;
    combat_flags &= ~0x800000;
    *(f32 *)(combat + 0x14) = 4.0f;
    combat[0x36] = 0;
    combat_flags &= ~0x2000000;
    combat[0x3C] = 1;
    *(s32 *)(combat + 0x78) = combat_flags;
    combat[0x44] = 1;
    *(s16 *)(vars + 0x3B4) = -0x40;
    if (*(s32 *)(combat + 4) < 2) {
        *(s32 *)(combat + 4) = 200;
        *(f32 *)(vars + 0x280) = (f32)*(s32 *)(vars + 0x284);
    }
    damage = vars + 0x288;
    f410_block = vars + 0x410;
    area_data = vars + 0x458;
    for (i = 0; i < 3; i++) {
        if (damage[i] < 2)
            damage[i] = 2;
    }
    if (vars[0x549] < 6) {
        *(f32 *)(vars + 0x280) = (f32)dark_cathedral_boss_health[vars[0x549]];
        *(s32 *)(vars + 0x284) = dark_cathedral_boss_health[vars[0x549]];
        if (func_0045D348()) {
            *(f32 *)(vars + 0x280) *= 4.0f;
            *(s32 *)(vars + 0x284) *= 4;
        }
        for (j = 0; j < 3; j++) {
            damage[j] = (f32)damage[j] * dark_cathedral_boss_damage_scale[vars[0x549]];
            damage[j] = damage[j] ? damage[j] : 1;
        }
    }
    *(s32 *)(vars + 0x56C) = 0x8CA;
    func_L01_00595AD0(moby, D_00223C20);
    func_L00_006219C0((f32)*(s32 *)(combat + 4));
    *(f32 *)(f410_block + 4) = 1.0f;
    *(s32 *)(f410_block + 8) |= 4;
    *(u16 *)(moby + 0x36) |= 0x10;
    func_L01_0056CA60(area_data);
    if (*(s32 *)(vars + 0x544) != -1)
        *(s32 *)(vars + 0x554) = (s32)((f32)*(s32 *)(vars + 0x544) * 50.0f);
    vars[0x54A] = 0;
    if (*(s32 *)(vars + 0x540) == -1)
        *(s32 *)(vars + 0x540) = *(s32 *)(vars + 0x534);
    func_L01_004E5570(moby);
}
