/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Shape;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[3];
    Shape *f24;
    u8 pad28[4];
    u8 f2C;
    u8 pad2D[4];
    u8 f31;
    u8 pad32[2];
    s16 f34;
    u8 pad36[0x3A];
    f32 f70;
} Moby;

typedef struct {
    u8 pad0[0x10];
    vu0_q velocity;
    u8 pad20[9];
    u8 damage;
} Hit;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} HitSlot;

extern HitSlot D_002424C0[];
extern f32 D_L07_0022250C;
extern Hit *moby_damage_get(Moby *, s32, s32);
extern f32 func_00472EB8(f32, f32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void func_0046CAB8(Moby *, s32 *, s32 *);
extern void moby_update_bounds(Moby *);
extern void func_0047BC58(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void func_0047BFE0(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern void func_L00_005F32B0(Moby *);
extern void func_L07_00542D30(Moby *, s32);

/* Breaks the object once when it is hit: debris thrown along the hit, a sound, and the broken shape at the same size. */
void func_L07_00402168(Moby *moby) {
    Hit *hit;
    s32 first;
    s32 second;

    if (moby->f20 != 0) {
        return;
    }
    if (moby->f2C == 0xFF || (&D_002424C0[0] + moby->f2C)->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 t;
        f32 spread;
        f32 ratio;
        vu0_q direction;

        t = (f32)hit->damage * 5.0f;
        spread = t * 0.25f;
        t = func_00472EB8(t - spread, t + spread);
        direction = vector_limit_length(vu0_resize_copy(hit->velocity, t * 0.020000001f), 0.24000001f);
        func_0046CAB8(moby, &first, &second);
        if (D_L07_0022250C < 0.9f) {
            func_0047BFE0(moby, first, direction, 1, 0x1E, moby->f70 * 5.0f, 2.0f, 4.0f, 2.0f, 4.0f, 0xFF, -1.0f, -1.0f,
                          0xB4, 0, 0);
        } else {
            func_0047BC58(moby, first, direction, 2.0f, 4.0f, 2.0f, 4.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
        }
        func_L00_005F32B0(moby);
        ratio = moby->f70 / moby->f24->f24;
        func_L07_00542D30(moby, 0x24E4);
        moby->f31 = 1;
        moby->f34 = 0;
        moby->f70 *= ratio;
        moby_update_bounds(moby);
        moby->f20 = 1;
    }
}
