/* cflags: -mvu0-use-vf0-vf5 @divpad -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xC];
    u8 f2C;
    u8 pad2D[0x43];
    f32 f70;
    u8 pad74[0x4C];
    vu0_q fC0;
} Moby;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} Record;

extern Record D_0023F100[];
extern f32 D_0022278C;

extern u8 *moby_damage_get(Moby *, s32, s32);
extern f32 rand_range(f32, f32);
extern void func_0046C1D8(Moby *, s32 *, s32 *);
extern void func_0047B320(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern vu0_q func_L01_0059EF68(Moby *, vu0_q, f32, f32, f32);
extern void explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_L00_005F08A0(Moby *);
extern void sound_play_moby(s32, s32, Moby *);
extern void moby_delete(Moby *);

/* Once the moby is hit, throws its parts off along its axis tipped up a little, leaves a flash of its size while that is
 * switched on, and removes it. position[0] is read before it is set, as on the disc: it is an argument of the call that sets it. */
void func_L10_003EE818(Moby *moby) {
    u8 *hit;

    if (moby->f2C == 0xFF || (&D_0023F100[0] + moby->f2C)->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        vu0_q saved[2];
        vu0_q position[1];
        s32 a;
        s32 b;
        vu0_q way = vu0_add_z_lit(moby->fC0, 0.15f);
        f32 speed = rand_range(15.0f, 25.0f);

        way = vu0_resize_open_in(way, speed * 0.016666668f, saved);
        func_0046C1D8(moby, &a, &b);
        func_0047B320(moby, a, way, 5.0f, 8.0f, 4.0f, 7.0f, 0xFF, 50.0f, 300.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
        if (D_0022278C < 0.9f) {
            vu0_q at = func_L01_0059EF68(moby, position[0], moby->f70 * -15.0f, moby->f70 * 0.0f, moby->f70 * 0.0f);

            position[0] = at;
            at = way;
            explosion_spawn(position[0], 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->f70 * 10.0f, 0.0f, 0.0f, 2.0f,
                          0, 0, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                          0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, vu0_scale_lit(at, 0.5f));
        }
        func_L00_005F08A0(moby);
        sound_play_moby(0, 0, moby);
        moby_delete(moby);
    }
}
