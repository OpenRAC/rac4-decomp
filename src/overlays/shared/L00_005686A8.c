/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x2C];
    u8 slot;
    u8 pad2D[0x43];
    f32 scale;
    u8 pad74[0x6C];
    vu0_q up;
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

extern HitSlot D_0023EBC0[];
extern f32 D_002222CC;
extern s32 D_00222290[2];
extern Hit *func_00474DD0(Moby *, s32, s32);
extern f32 func_004725D8(f32, f32);
extern vu0_q func_004FE080(vu0_q, f32);
extern void func_0046C1D8(Moby *, s32 *, s32 *);
extern void func_0046BDD0(Moby *);
extern s32 func_004E1F90(s32, s32, Moby *);
extern s32 func_0041B500(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_0047B320(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void func_0047B6A8(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);

/* When the object is hit, bursts it: sparks and debris thrown along the hit. */
void func_L00_005686A8(Moby *moby) {
    Hit *hit;
    s32 first;
    s32 second;

    if (moby->slot == 0xFF || (&D_0023EBC0[0] + moby->slot)->moby != moby) {
        hit = 0;
    } else {
        hit = func_00474DD0(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        vu0_q axis = moby->up;
        vu0_q base;
        vu0_q direction;
        f32 t;
        f32 spread;

        func_004FE080(axis, 1.0f);
        t = (f32)hit->damage * 8.0f;
        base = vu0_scale_xyz(axis, vu0_float_x(moby->scale + moby->scale));
        spread = t * 0.25f;
        t = func_004725D8(t - spread, t + spread);
        direction = vu0_add_xyz(base, vu0_resize_copy(hit->velocity, t * 0.016666668f));
        direction = func_004FE080(direction, 0.36666667f);
        func_0046C1D8(moby, &first, &second);
        t = func_004725D8(2.0f, 4.0f);
        func_0041B500(*(vu0_q *)((u8 *)moby + 0x10), 0, 0x19, 0x14, 0x14, 0x14, 0x2D, (s16)(s32)t,
                      moby->scale * 13.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7,
                      0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                      *(vu0_q *)D_00222290);
        if (D_002222CC < 0.9f) {
            func_0047B6A8(moby, first, direction, 1, 0x23, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f,
                          0xB4, 0, 0);
        } else {
            func_0047B320(moby, first, direction, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23,
                          1.0f, 1.0f, 0, 3, 0, 0);
        }
        func_004E1F90(0, 0, moby);
        func_0046BDD0(moby);
    }
}
