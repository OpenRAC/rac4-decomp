/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x2C];
    u8 f2C;
    u8 pad2D[0x43];
    f32 f70;
} Moby;

typedef struct {
    u8 pad0[0x10];
    vu0_q velocity;
    u8 pad20[4];
    s32 flags;
    u8 pad28;
    u8 damage;
} Hit;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} HitSlot;

extern HitSlot D_002424C0[];
extern Hit *moby_damage_get(Moby *, s32, s32);
extern f32 func_00472EB8(f32, f32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void func_0046CAB8(Moby *, s32 *, s32 *);
extern void func_0047BC58(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void func_0047BFE0(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern void func_L00_005F32B0(Moby *);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void func_0046C6B0(Moby *);

/* Breaks the object when it is hit: debris thrown along the hit, of a kind that depends on the hit's flags, and removes it. */
void func_L07_00401F30(Moby *moby) {
    Hit *hit;
    s32 first;
    s32 second;

    if (moby->f2C == 0xFF || (&D_002424C0[0] + moby->f2C)->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 t;
        f32 spread;
        vu0_q direction;

        t = (f32)hit->damage * 8.0f;
        spread = t * 0.25f;
        t = func_00472EB8(t - spread, t + spread);
        direction = vector_limit_length(vu0_resize_copy(hit->velocity, t * 0.020000001f), 0.28000003f);
        func_0046CAB8(moby, &first, &second);
        if (hit->flags & 0x88000) {
            func_0047BFE0(moby, first, direction, 1, 0x1E, moby->f70 * 4.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f,
                          0xB4, 0, 0);
        } else {
            func_0047BC58(moby, first, direction, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
        }
        func_L00_005F32B0(moby);
        func_004E2EF0(0, 0, moby);
        func_0046C6B0(moby);
    }
}
