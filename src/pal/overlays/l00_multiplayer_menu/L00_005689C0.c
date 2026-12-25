/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef int u128 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x2C - 0x21];
    u8 f2C;
} Moby;
typedef struct { u8 pad0[0x10]; vu0_q f10; u8 pad20[0x29 - 0x20]; u8 f29; } Hit;
typedef struct { u8 pad0[0x3C]; void *moby; } Record;

extern Record D_002424C0[];
extern u8 *moby_damage_get(u8 *, s32, s32);
extern f32 func_00472EB8(f32, f32);
extern u128 vector_limit_length(u128, f32);
extern void func_0046CAB8(u8 *, s32 *, s32 *);
extern void func_0047BC58(u8 *, s32, u128, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, u8 *, s32);
extern void func_L00_005F32B0(u8 *);
extern void func_L00_005F3310(u8 *, s32, s32, s32, f32);
extern void func_004E2EF0(s32, s32, u8 *);
extern void func_0046C6B0(u8 *);


/* Once the moby is hit, throws it away from the hit and removes it. */
void func_L00_005689C0(u8 *moby) {
    u8 *hit;

    if (moby[0x2C] == 0xFF || (&D_002424C0[0] + moby[0x2C])->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 k = (f32)hit[0x29] * 7.0f;
        f32 range = func_00472EB8(k - k * 0.25f, k + k * 0.25f);
        vu0_q dir;
        u128 vel;
        s32 a;
        s32 b;

        dir = vu0_resize_copy(*(vu0_q *)(hit + 0x10), range * 0.020000001f);
        vel = vector_limit_length((u128)dir, 0.34000003f);
        func_0046CAB8(moby, &a, &b);
        func_0047BC58(moby, a, vel, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 5.0f, 3.0f, 5.0f, 11.0f, -1.0f, 1.0f, 1.0f, 0, 3, 0, 0);
        func_L00_005F32B0(moby);
        func_L00_005F3310(moby, 0x80800, 2, 3, 1.0f);
        func_004E2EF0(0, 0, moby);
        func_0046C6B0(moby);
    }
}
