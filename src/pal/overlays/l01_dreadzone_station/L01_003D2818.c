/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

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

extern HitSlot hit_records[];
extern u8 *moby_damage_get(u8 *, s32, s32);
extern s32 func_004E2EF0(s32, s32, void *);
extern f32 func_00472EB8(f32, f32);
extern u128 vector_limit_length(u128, f32);
extern void func_0046CAB8(u8 *, s32 *, s32 *);
extern void func_0047BC58(u8 *, s32, u128, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void func_L00_005F32B0(u8 *);
extern void moby_spawn_copy(u8 *, s32, s32);
extern void func_0046C6B0(void *);


/* Reacts to a hit on the object's slot: debris burst thrown along the hit, a sound, then removes it. */
void func_L01_003D2818(u8 *moby) {
    u8 *hit;
    s32 first;
    s32 second;

    if (moby[0x2C] == 0xFF || (&hit_records[0] + moby[0x2C])->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 t;
        f32 spread;
        vu0_q direction;

        t = (f32)hit[0x29] * 8.0f;
        spread = t * 0.25f;
        t = func_00472EB8(t - spread, t + spread);
        direction = vector_limit_length(vu0_resize_copy(*(vu0_q *)(hit + 0x10), t * 0.020000001f), 0.34000003f);
        func_0046CAB8(moby, &first, &second);
        func_0047BC58(moby, first, direction, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
        func_L00_005F32B0(moby);
        moby_spawn_copy(moby, 0x245C, 0);
        func_004E2EF0(0, 0, moby);
        func_0046C6B0(moby);
    }
}
