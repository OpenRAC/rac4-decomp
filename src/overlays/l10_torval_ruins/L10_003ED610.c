/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xB];
    u8 f2C;
    u8 pad2D[0x43];
    f32 scale;
    u8 pad74[0x38];
    s16 *vars;
    u8 padB0[0x30];
    vu0_q fE0;
} Moby;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} Record;

typedef struct {
    u8 pad0[0x2C];
    f32 damage;
} Hit;

typedef struct {
    f32 x, y, z;
} Point;

extern Record D_0023F100[];
extern f32 D_0022278C;
extern s32 D_00222750[2];
extern Point D_0039D590[4];
extern Hit *func_00474DD0(Moby *, s32, s32);
extern s32 func_00472590(s32, s32);
extern s32 func_00453508(s16 *);
extern void func_00473A88(Moby *, s32, s32);
extern void func_0046C1D8(Moby *, s32 *, s32 *);
extern vu0_q func_L01_0059EF68(void *, vu0_q, f32, f32, f32);
extern s32 func_0041B500(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_0047B6A8(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern void func_L00_005F08A0(Moby *);
extern void func_004E19D8(s32, Moby *);
extern s32 func_004E1F90(s32, s32, Moby *);
extern void func_0046BDD0(Moby *);
extern void func_L10_003EDC08(Moby *);

/* Runs a barrel that is set off by a hit: it waits, burns down while hits shorten its time, and then blows up.
 * position is read before it is set, as on the disc: the lq $a1 in front of func_L01_0059EF68. */
void func_L10_003ED610(Moby *moby) {
    s16 *timer = moby->vars;
    Hit *hit;

    switch (moby->state) {
    case 0:
        *timer = func_00472590(80, 100);
        moby->f2C = 0xFF;
        func_00473A88(moby, 1, -1);
        break;
    case 1:
        if (moby->f2C == 0xFF || (&D_0023F100[0] + moby->f2C)->moby != moby) {
            hit = 0;
        } else {
            hit = func_00474DD0(moby, 0x0FFFFFFF, 0);
        }
        if (hit != 0) {
            func_004E1F90(0, 4, moby);
            func_00473A88(moby, 2, -1);
        }
        break;
    case 2:
        func_00453508(timer);
        if (*timer <= 0 || D_0022278C > 0.9f) {
            func_00473A88(moby, 3, -1);
        }
        if (moby->f2C == 0xFF || (&D_0023F100[0] + moby->f2C)->moby != moby) {
            hit = 0;
        } else {
            hit = func_00474DD0(moby, 0x0FFFFFFF, 0);
        }
        if (hit != 0) {
            *timer -= (s32)(hit->damage * 2.0f);
            moby->f2C = 0xFF;
        }
        func_L10_003EDC08(moby);
        break;
    case 3: {
        vu0_q position;
        vu0_q direction;
        s32 source;
        s32 other;

        func_0046C1D8(moby, &source, &other);
        position = func_L01_0059EF68(moby, position, moby->scale * D_0039D590[1].x, moby->scale * D_0039D590[1].y,
                                      moby->scale * D_0039D590[1].z);
        {
            /* FAKEMATCH: where position is. A nested function, only so that position lives on the stack and the call above writes straight into it. */
            __inline__ vu0_q place(void) {
                return position;
            }

            func_0041B500(place(), 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->scale * 5.5f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0,
                          0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0,
                          0, 0, *(vu0_q *)D_00222750);
            direction = vu0_resize_at(&moby->fE0, 6.0f * 0.016666668f);
            func_0047B6A8(moby, source, direction, 1, 0x23, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
            func_L00_005F08A0(moby);
            func_004E19D8(0, moby);
            func_004E1F90(1, 0, moby);
            func_0046BDD0(moby);
        }
        break;
    }
    }
}
