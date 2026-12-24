/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x9];
    u8 f29;
} Hit;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} HitSlot;

struct Moby {
    u8 pad0[0x2C];
    u8 hit_slot;
};

extern HitSlot D_002423C0[];
extern Hit *func_00474DD0(Moby *, s32, s32);
extern f32 func_004725D8(f32, f32);
extern vu0_q func_004FE080(vu0_q, f32);
extern void func_0046C1D8(Moby *, s32 *, s32 *);
extern void func_0047B320(Moby *, s32, vu0_q, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32,
                          s32, s32, s32, s32);
extern void func_L00_005F08A0(Moby *);
extern void func_L01_005A0A30(Moby *, s32, s32);
extern s32 func_004E1F90(s32, s32, Moby *);
extern void func_0046BDD0(Moby *);

/* When the moby has been hit, throws it back with a random speed along the hit direction, spawns the
 * effect and the sound and removes it. */
void func_L01_003D24C0(Moby *moby) {
    Hit *hit;

    if (moby->hit_slot == 0xFF || (&D_002423C0[0] + moby->hit_slot)->moby != moby) {
        hit = 0;
    } else {
        hit = func_00474DD0(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 force = hit->f29 * 8.0f;
        f32 spread = force * 0.25f;
        f32 speed = func_004725D8(force - spread, force + spread);
        vu0_q push = func_004FE080(vu0_resize_copy(hit->position, speed * (1.0f / 60.0f)), 0.28333336114883423f);
        s32 bone;
        s32 other;

        func_0046C1D8(moby, &bone, &other);
        func_0047B320(moby, bone, push, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                      0, 3, 0, 0);
        func_L00_005F08A0(moby);
        func_L01_005A0A30(moby, 0x245C, 0);
        func_004E1F90(0, 0, moby);
        func_0046BDD0(moby);
    }
}
