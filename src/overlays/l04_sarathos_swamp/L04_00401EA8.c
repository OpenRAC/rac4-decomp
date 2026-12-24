/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    vu0_q velocity;
    u8 pad20[9];
    u8 damage;
    u8 pad2A[0x12];
    u8 *moby;
} Hit;

typedef struct {
    u8 pad0[0x3C];
    u8 *moby;
} HitSlot;

extern HitSlot D_0023EEC0[];
extern u8 *func_00474DD0(u8 *, s32, s32);
extern s32 func_004E1F90(s32, s32, void *);
extern f32 func_004725D8(f32, f32);
extern u128 func_004FE080(u128, f32);
extern void func_0047B320(u8 *, s32, u128, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, f32, f32, s32, s32, s32, s32, s32);
extern void func_L04_00402050(u8 *);
extern void func_0046BDD0(void *);


/* Reacts to a hit on the object's slot: debris burst thrown along the hit, a sound, then removes it. */
void func_L04_00401EA8(u8 *moby) {
    u8 *hit;

    if (moby[0x2C] == 0xFF || (&D_0023EEC0[0] + moby[0x2C])->moby != moby) {
        hit = 0;
    } else {
        hit = func_00474DD0(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 t;
        f32 spread;
        vu0_q direction;

        t = (f32)hit[0x29] * 15.0f;
        spread = t * 0.25f;
        t = func_004725D8(t - spread, t + spread);
        direction = func_004FE080(vu0_resize_copy(*(vu0_q *)(hit + 0x10), t * 0.016666668f), 0.283333361f);
        func_0047B320(moby, 0xF, direction, 5.0f, 9.0f, 5.0f, 9.0f, 0xFF, 30.0f, -1.0f, 0xB4, 0, 0, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
        func_L04_00402050(moby);
        func_004E1F90(0, 0, moby);
        func_0046BDD0(moby);
    }
}
