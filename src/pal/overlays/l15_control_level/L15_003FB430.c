/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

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

extern HitSlot D_002424C0[];
extern u8 *moby_damage_get(u8 *, s32, s32);
extern s32 func_004E2EF0(s32, s32, void *);
extern f32 func_00472EB8(f32, f32);
extern void func_0046CAB8(u8 *, s32 *, s32 *);
extern void func_0047BC58(u8 *, s32, u128, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void func_L00_005F32B0(u8 *);
extern void func_0046C6B0(void *);


/* Reacts to a hit on the object's slot: debris burst thrown along the hit, a sound, then removes it. */
void func_L15_003FB430(u8 *moby) {
    u8 *hit;
    s32 first;
    s32 second;

    if (moby[0x2C] == 0xFF || (&D_002424C0[0] + moby[0x2C])->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        vu0_q direction;
        f32 speed;

        speed = func_00472EB8(0.1f, 0.3f) * 0.020000001f;
        direction = vu0_resize_copy(vu0_neg_xyz(*(vu0_q *)(moby + 0xE0)), speed);
        func_0046CAB8(moby, &first, &second);
        func_0047BC58(moby, first, direction, 2.0f, 6.0f, 0.0f, 0.0f, 0xFF, 0xB4, 0, 0, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
        func_L00_005F32B0(moby);
        func_004E2EF0(0, 0, moby);
        func_0046C6B0(moby);
    }
}
