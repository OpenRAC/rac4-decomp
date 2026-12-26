#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern u8 *func_L00_005DD000(s32 arg0, s32 arg1);
extern f32 func_L00_005E6118(f32, f32);
extern void func_L00_005F1180(void *, void *);
extern void func_L00_005F9BC0(void *);
extern void func_L00_005FA008(void *, void *, s32);
extern void func_L00_005FE398(void *, f32, f32, f32, f32);
extern void func_L00_005FE408(void *, f32, f32, f32, f32, f32, f32, f32);
extern void func_L00_005FE4A8(void *, f32, f32, f32);
extern void station_turret_update(void *);
extern s32 station_turret_anim_sets[];

/* Spawns a turret (class 0x2689) for the boss at pos, sets up its collision, motion and health
   (170 when unset), counts it on the boss and runs its first update. Returns it. */
u8 *station_turret_spawn(u8 *boss, u128 pos, s32 spawn_arg, s32 angle_step, s32 shot_damage) {
    u8 *obj;
    u8 *s6;
    u8 *s5;
    u8 *s1;
    u8 *p;
    u8 *q;
    u8 *r;
    s32 i;

    obj = func_L00_005DD000(0x2689, 0x4F0);
    func_L00_005F1180(obj, boss);
    s6 = *(u8 **)(obj + 0xAC);
    *(u16 *)(obj + 0x74) = *(u16 *)(boss + 0x74);
    *(u128 *)(obj + 0x10) = pos;
    s5 = s6 + 0x280;
    *(u128 *)(s6 + 0x450) = pos;
    s1 = s6 + 0x50;
    *(s32 *)(s6 + 0x438) = spawn_arg;
    *(u16 *)(obj + 0x34) |= 0x20;
    *(u8 **)(s6 + 0x1C) = s1;
    *(u8 **)s6 = s5;
    *(f32 *)(s6 + 0x444) = func_L00_005E6118(12.0f, 19.0f) * (f32)angle_step * 0.017453292f;
    func_L00_005F9BC0(obj);
    func_L00_005FE398(obj, 1.75f, 1.0f, 2.0f, 6.0f);
    func_L00_005FE408(obj, 0.008333334f, 0.008333334f, 0.125f, 0.15f, 0.10000000894f, 0.10000000894f, 0.26666668f);
    func_L00_005FE4A8(obj, 0.0077570192f, 0.0077570192f, 0.41887906f);
    *(f32 *)(s1 + 0x14) = 2.0f;
    *(f32 *)(s1 + 0x10) = 0.5f;
    *(s32 *)(s6 + 0x50) = 0x101;
    *(s32 *)(s1 + 4) = 0;
    func_L00_005FA008(obj, station_turret_anim_sets, 0);
    p = s6 + 0x3F0;
    *(f32 *)(p + 4) = 16.0f;
    *(s32 *)(p + 8) |= 4;
    *(u16 *)(obj + 0x36) |= 0x10;
    *(s16 *)(s5 + 0x2C) = 8;
    *(u8 *)(s5 + 0x30) = 0x14;
    *(u8 *)(s5 + 0x32) = 0xE;
    *(f32 *)(s5 + 0x14) = 1.25f;
    *(u8 *)(s5 + 0x3C) = 1;
    *(s32 *)(s5 + 0x78) &= ~0x100;
    *(s32 *)(s5 + 0x78) &= ~0x400;
    *(u8 *)(s5 + 0x36) = 0;
    if (*(s32 *)(s5 + 4) < 2) {
        s32 t = 0xAA;
        *(s32 *)(s5 + 4) = t;
        *(f32 *)(s6 + 0x280) = (f32)t;
    }
    i = 2;
    q = s6 + 0x28A;
    for (; i >= 0; i--) {
        *q-- = shot_damage;
    }
    *(f32 *)(obj + 0x70) = *(f32 *)(*(u8 **)(obj + 0x24) + 0x24) * 1.25f;
    r = *(u8 **)(boss + 0xAC);
    *(s32 *)(r + 0x6C8) += 1;
    *(s32 *)(s6 + 0x47C) = -1;
    *(s32 *)(s6 + 0x464) = *(s32 *)(r + 0x408);
    station_turret_update(obj);
    return obj;
}
