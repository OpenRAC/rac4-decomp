/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xC];
    u8 f2C;
    u8 pad2D[0x43];
    f32 f70;
    u8 pad74[0x5C];
    vu0_q fD0;
} Moby;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} Record;

extern Record D_0023EFC0[];
extern f32 D_0022268C;

extern u8 *moby_damage_get(Moby *, s32, s32);
extern f32 rand_range(f32, f32);
extern void func_0046C1D8(Moby *, s32 *, s32 *);
extern void func_0047B6A8(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern vu0_q func_L01_0059EF68(Moby *, vu0_q, f32, f32, f32);
extern void moby_spawn_copy(Moby *, s32, s32);
extern void func_L02_00550CF8(Moby *, vu0_q, vu0_q, s32, s32, s32, vu0_q, s32, f32, f32, f32, f32, f32);
extern void func_L00_005F08A0(Moby *);
extern void sound_play_moby(s32, s32, Moby *);
extern void moby_delete(Moby *);

/* Once the moby is hit, throws its parts off along its third axis, makes a blast of its size while that is switched on, and
 * removes it. position[0] is read before it is set, as on the disc: it is an argument of the call that sets it. */
void func_L14_003EC138(Moby *moby) {
    u8 *hit;

    if (moby->f2C == 0xFF || (&D_0023EFC0[0] + moby->f2C)->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 speed = rand_range(3.75f, 6.25f);
        vu0_q saved[2];
        vu0_q position[1];
        vu0_q way;
        s32 a;
        s32 b;

        way = vu0_resize_copy_in(moby->fD0, speed * 0.016666668f, saved);
        func_0046C1D8(moby, &a, &b);
        func_0047B6A8(moby, a, way, 1, 0x23, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
        if (D_0022268C < 0.9f) {
            position[0] = func_L01_0059EF68(moby, position[0], moby->f70 * 0.0f, moby->f70 * 8.0f, moby->f70 * 0.0f);
            func_L02_00550CF8(moby, position[0], way, 0, 0, 1, way, 8, 0.083333336f, moby->f70 * 7.0f, moby->f70 * 25.0f,
                              moby->f70 * 20.0f, moby->f70 * 35.0f);
        }
        func_L00_005F08A0(moby);
        moby_spawn_copy(moby, 0x26C0, 0);
        sound_play_moby(0, 0, moby);
        moby_delete(moby);
    }
}
