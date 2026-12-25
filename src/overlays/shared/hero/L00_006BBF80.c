/* cflags: @divpad -G16 */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x24];
    f32 x24;
} MobyClass;

typedef struct {
    u8 pad0[0x10];
    u128 x10;
    u8 pad20[0x24 - 0x20];
    MobyClass *x24;
    u8 pad28[0x30 - 0x28];
    u8 x30;
    u8 x31;
    u16 x32;
    u16 x34;
    u8 pad36[0x70 - 0x36];
    f32 x70;
    u8 pad74[0x98 - 0x74];
    s32 x98;
    u8 pad9C[0xA8 - 0x9C];
    s32 xA8;
    u8 padAC[0xF0 - 0xAC];
    u128 xF0;
} Moby;

typedef struct {
    u8 pad0[0x2B0];
    s32 x2B0;
} Sub2DF0;

typedef struct {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[0xAC - 0x21];
    Sub2DF0 *xAC;
} Obj2DF0;

typedef struct {
    u8 pad0[0x67];
    u8 x67;
} Sub2EF4;

typedef struct {
    u8 pad0[0x2B0];
    Sub2EF4 *x2B0;
    u8 pad2B4[0x2E8 - 0x2B4];
    s32 x2E8;
} Obj2EF4;

typedef struct Hero Hero;
typedef struct {
    u8 pad0[0x3C];
    s32 (*x3C)(Hero *, s32, s32, s32, s32);
} HeroVt;

struct Hero {
    u8 pad0[0x14];
    HeroVt *x14;
    u8 pad18[0xA0 - 0x18];
    u128 xA0;
    u128 xB0;
    u8 padC0[0x150 - 0xC0];
    u128 x150;
    u8 pad160[0x3BA - 0x160];
    s16 x3BA;
    u8 pad3BC[0x408 - 0x3BC];
    s16 x408;
    s16 x40A;
    u8 pad40C[0x414 - 0x40C];
    s16 x414;
    s16 x416;
    u8 pad418[0x2662 - 0x418];
    u8 x2662;
    u8 x2663;
    u8 pad2664[0x266D - 0x2664];
    u8 x266D;
    u8 pad266E[0x2DF0 - 0x266E];
    Obj2DF0 *x2DF0;
    u8 pad2DF4[0x2E20 - 0x2DF4];
    s32 x2E20;
    u8 pad2E24[0x2ED6 - 0x2E24];
    u8 x2ED6;
    u8 pad2ED7[0x2EE8 - 0x2ED7];
    s32 x2EE8;
    u8 pad2EEC[0x2EF0 - 0x2EEC];
    Moby *x2EF0;
    Obj2EF4 *x2EF4;
};

extern void hero_reset_inventory(Hero *);
extern void func_00522BF8(Hero *, s32);
extern u128 vector_limit_length(u128, f32);
extern void func_0047B6A8(Moby *, s32, u128, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32);
extern void sound_play_class_on_moby(s32, s32, Moby *, s32);
extern void func_0053CCF0(Obj2EF4 *, u32, u16, s32);
extern void explosion_spawn(u128, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u128);

typedef struct { s32 v; } S4;
extern S4 is_multiplayer;
extern s32 D_001723B4[];
extern u128 D_00222290;

/* Blows the hero up: hides and resets his moby, puts him in state 0, drops what he holds in
   multiplayer, detaches from a vehicle and spawns the explosion, particles and sound. */
void func_L00_006BBF80(Hero *hero) {
    Moby *moby = hero->x2EF0;

    if (moby != NULL) {
        u128 velocity;
        moby->x30 = 0xFF;
        moby->x32 = 0x40;
        moby->x31 = 1;
        moby->x10 = hero->xA0;
        moby->xF0 = hero->xB0;
        moby->x34 |= 1;
        moby->xA8 = 0;
        moby->x31 = 0;
        hero->x14->x3C(hero, 0, 1, 0, 1);
        if (is_multiplayer.v == 1) {
            hero_reset_inventory(hero);
            if (hero->x2EE8 != 0) {
                func_00522BF8(hero, 0);
            }
        }
        hero->x2663 = 1;
        hero->x3BA = 0xC8;
        hero->x414 = 0;
        hero->x416 = 0;
        hero->x40A = 0;
        hero->x408 = 0;
        if (is_multiplayer.v != 1) {
            hero->x2E20 = 0;
        }
        hero->x2EF0->x34 &= 0xEFFF;
        hero->x2EF0->x98 = 0;
        velocity = vector_limit_length(hero->x150, 1.0f / 12.0f);
        if (is_multiplayer.v == 1) {
            f32 scale = moby->x70 / moby->x24->x24;
            moby->x70 = moby->x24->x24 * 2.0f;
            func_0047B6A8(moby, 0x7FFF, velocity, 1, 0x14, 0xFF, 0xB4, 0, -0.2f, 3.0f, 6.0f, 5.0f, 15.0f, -1.0f, -1.0f, 0);
            moby->x70 = moby->x24->x24 * scale;
            sound_play_class_on_moby(0x3D, 0, hero->x2EF0, 0x251C);
        }
    }
    hero->x2662 = 2;
    if (hero->x2DF0 != NULL) {
        s32 b = hero->x2DF0->x20;
        if (b == 0xFE) {
        } else if (b == 0xFD) {
        } else if (hero->x2DF0->xAC != NULL) {
            hero->x2DF0->xAC->x2B0 = 1;
        }
    }
    if (hero->x2EF4 != NULL && hero->x266D != 0) {
        Obj2EF4 *e = hero->x2EF4;
        Sub2EF4 *child = e->x2B0;
        e->x2E8 = 0;
        if (child->x67 < 9 || child->x67 > 11) {
            func_0053CCF0(hero->x2EF4, 0xFFFFFFFFU, 6, D_001723B4[0]);
        }
    }
    if (is_multiplayer.v == 1) {
        explosion_spawn(hero->xA0, 1, 0xF, 0xA, 4, 8, 0x19, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                      0, 0, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, D_00222290);
    } else {
        explosion_spawn(hero->xA0, 1, 0xF, 0xA, 4, 8, 0x19, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                      0, 1, 0, 0, 1, 1, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, D_00222290);
    }
    hero->x2ED6 = 1;
}
