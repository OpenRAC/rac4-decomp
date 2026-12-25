/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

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

extern Record D_002424C0[];
extern f32 D_L14_0022270C;

extern u8 *moby_damage_get(Moby *, s32, s32);
extern f32 func_00472EB8(f32, f32);
extern void func_0046CAB8(Moby *, s32 *, s32 *);
extern void func_0047BFE0(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern vu0_q func_L01_005A32E0(Moby *, vu0_q, f32, f32, f32);
extern void moby_spawn_copy(Moby *, s32, s32);
extern void func_L02_00554A30(Moby *, vu0_q, vu0_q, s32, s32, s32, vu0_q, s32, f32, f32, f32, f32, f32);
extern void func_L00_005F32B0(Moby *);
extern void func_004E2EF0(s32, s32, Moby *);
extern void func_0046C6B0(Moby *);

/* Once the moby is hit, throws its parts off along its third axis, makes a blast of its size while that is switched on, and
 * removes it. position[0] is read before it is set, as on the disc: it is an argument of the call that sets it. */
void func_L14_003EC768(Moby *moby) {
    u8 *hit;

    if (moby->f2C == 0xFF || (&D_002424C0[0] + moby->f2C)->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 speed = func_00472EB8(3.75f, 6.25f);
        vu0_q saved[2];
        vu0_q position[1];
        vu0_q way;
        s32 a;
        s32 b;

        way = vu0_resize_copy_in(moby->fD0, speed * 0.020000001f, saved);
        func_0046CAB8(moby, &a, &b);
        func_0047BFE0(moby, a, way, 1, 0x23, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
        if (D_L14_0022270C < 0.9f) {
            position[0] = func_L01_005A32E0(moby, position[0], moby->f70 * 0.0f, moby->f70 * 8.0f, moby->f70 * 0.0f);
            func_L02_00554A30(moby, position[0], way, 0, 0, 1, way, 8, 0.10000001f, moby->f70 * 7.0f, moby->f70 * 25.0f,
                              moby->f70 * 20.0f, moby->f70 * 35.0f);
        }
        func_L00_005F32B0(moby);
        moby_spawn_copy(moby, 0x26C0, 0);
        func_004E2EF0(0, 0, moby);
        func_0046C6B0(moby);
    }
}
