#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Hero *, s32, s32, s32, s32);
} Vt;

typedef struct {
    u8 pad0[0x32];
    u8 f32;
} Info;

struct Hero {
    u8 pad0[0x14];
    Vt *f14;
    u8 pad18[0x104 - 0x18];
    f32 f104;
    f32 f108;
    u8 pad10C[0x1F0 - 0x10C];
    f32 f1F0;
    f32 f1F4;
    f32 f1F8;
    f32 f1FC;
    u8 pad200[0x204 - 0x200];
    f32 f204;
    u8 pad208[0x240 - 0x208];
    f32 f240;
    u8 pad244[0x644 - 0x244];
    s32 f644;
    u8 pad648[0x1FB0 - 0x648];
    f32 f1FB0;
    u8 pad1FB4[0x1FE4 - 0x1FB4];
    s32 f1FE4;
    u8 pad1FE8[0x24B8 - 0x1FE8];
    s32 f24B8;
    u8 pad24BC[0x25C4 - 0x24BC];
    f32 f25C4;
    u8 pad25C8[0x25CC - 0x25C8];
    s32 f25CC;
    u8 pad25D0[0x266C - 0x25D0];
    u8 f266C;
    u8 pad266D[0x2E88 - 0x266D];
    s32 f2E88;
    s32 f2E8C;
    s32 f2E90;
    u8 pad2E94[0x2EF0 - 0x2E94];
    u8 *f2EF0;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 f2F10;
    s32 f2F14;
    u8 pad2F18[0x2F24 - 0x2F18];
    f32 f2F24;
    u8 pad2F28[0x2F60 - 0x2F28];
    s32 f2F60;
    s32 f2F64;
};

extern void func_005140F0(Hero *hero);
extern void moby_get_rgb(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3);
extern u8 *moby_spawn_pal(s32 classId, s32 privateSize);
extern void moby_set_skin_bits(char *p, int a);
extern s32 vehicle_color_get(s32 arg0);

extern s32 is_multiplayer;
extern Info *D_0021E078__pal;
extern u8 *D_L00_0021E070;
u8 *D_00220580 = 0;

/* Sets a hero's default tuning values and calls its setup method. When `is_multiplayer` is 1 it also
   resets the moby at +0x2EF0 and the related timers. */
void hero_init_defaults(Hero *hero)
{
    Vt *vt;
    s32 slot;

    hero->f1F0 = 1.05f;
    hero->f1F4 = 0.7f;
    hero->f1F8 = 1.05f;
    hero->f1FC = 0.7f;
    vt = hero->f14;
    hero->f204 = 0.45f;
    hero->f240 = 0.2025f;
    hero->f24B8 = 0;
    hero->f25CC = 0;
    hero->f644 = 1;
    vt->f3C(hero, 0, 1, 0, 1);
    hero->f266C = 0;
    hero->f1FE4 = 0x23;
    hero->f104 = 1.0f;
    hero->f108 = 1.0f;
    hero->f25C4 = 1.0f;
    hero->f1FB0 = 0.75f;
    func_005140F0(hero);
    moby_get_rgb(hero->f2EF0, &hero->f2E88, &hero->f2E8C, &hero->f2E90);
    if (is_multiplayer == 1) {
        hero->f2F64 = 0;
        hero->f2F60 = 0;
        if (D_0021E078__pal->f32 != 0) {
            if (D_00220580 == 0) {
                D_00220580 = moby_spawn_pal(0x2751, 0x80);
            }
            slot = hero->f2F10;
            moby_set_skin_bits((char *)hero->f2EF0, slot);
            *(s32 *)(hero->f2EF0 + 0x60) = vehicle_color_get(slot);
            (D_L00_0021E070 + hero->f2F10)[0xFA] = 0;
            hero->f2F24 = 50.0f;
            hero->f2F14 = 0;
            hero->f2EF0[0x23] = 0x80;
            *(u16 *)(hero->f2EF0 + 0x34) &= 0xDFFF;
            *(u16 *)(hero->f2EF0 + 0x36) &= 0xFFF7;
        }
    }
}
