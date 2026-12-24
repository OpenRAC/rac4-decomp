/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"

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

extern u8 *func_00474DD0(Moby *, s32, s32);
extern f32 func_004725D8(f32, f32);
extern void func_0046C1D8(Moby *, s32 *, s32 *);
extern void func_0047B6A8(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern vu0_q func_L01_0059EF68(Moby *, vu0_q, f32, f32, f32);
extern void func_L01_005A0A30(Moby *, s32, s32);
extern void func_L02_00550CF8(Moby *, vu0_q, vu0_q, s32, s32, s32, vu0_q, s32, f32, f32, f32, f32, f32);
extern void func_L00_005F08A0(Moby *);
extern void func_004E1F90(s32, s32, Moby *);
extern void func_0046BDD0(Moby *);

/* Once the moby is hit, throws its parts off along its third axis, makes a blast of its size while that is switched on, and
 * removes it. position[0] is read before it is set, as on the disc: it is an argument of the call that sets it. */
void func_L14_003EC138(Moby *moby) {
    u8 *hit;

    if (moby->f2C == 0xFF || (&D_0023EFC0[0] + moby->f2C)->moby != moby) {
        hit = 0;
    } else {
        hit = func_00474DD0(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 speed = func_004725D8(3.75f, 6.25f);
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
        func_L01_005A0A30(moby, 0x26C0, 0);
        func_004E1F90(0, 0, moby);
        func_0046BDD0(moby);
    }
}
