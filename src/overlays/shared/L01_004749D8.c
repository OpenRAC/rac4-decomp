/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[3];
    u8 fF;
    u8 pad10[4];
    s32 f14;
} Vars;
typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern s32 D_002239D0[2];
extern s32 func_004E1F90(s32, s32, Moby *);
extern void func_0046C978(Moby *, s32, vu0_q *);
extern vu0_q func_L01_00474688(s32);
extern f32 func_00472690(void);
extern s32 func_00472590(s32, s32);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern f32 func_004725D8(f32, f32);
extern s32 func_00453C68(s32, s32, f32);
extern void func_L00_006093E8(vu0_q *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);

/* The distance between two points; ones is (1, 1, 1, 1). */
static __inline__ f32 distance(vu0_q a, vu0_q b, vu0_q ones) {
    vu0_q saved[2];

    a = vu0_sub_xyz(a, b);
    a = vu0_mul(a, a);
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(a, ones), saved));
}

/* Sets the w lane of a vector in place. */
static __inline__ void set_w(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

/* Draws four sparks into the point of a charging weapon, from places round its target, and starts its sound. */
void func_L01_004749D8(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q spot;
    vu0_q speed;
    vu0_q drag;
    vu0_q target;
    vu0_q ones;
    s32 i;

    if (vars->f14 == -1) {
        vars->f14 = func_004E1F90(0, 4, moby);
    }
    vars->fF = 1;
    func_0046C978(moby, 0, &spot);
    target = func_L01_00474688(vars->f8);
    ones = vu0_ones();
    for (i = 3; i >= 0; i--) {
        f32 radius = vec_w(target) - 0.1f;
        f32 turn = func_00472690();
        vu0_q start = vu0_add_xyz(target, func_004FE850(D_002239D0, radius, turn, func_00472690()));
        s32 delay = func_00472590(1, 1);
        s32 life = func_00472590(0x28, 0x50);
        s32 fade = func_00472590(4, 8);
        f32 length = distance(start, spot, ones);
        f32 inverse = 1.0f / length;
        f32 rate = length / (f32)(delay + (life >> 1) + 1);
        vu0_q way = vu0_sub_xyz(start, spot);
        s32 color;
        vu0_q slow;

        slow = 0;
        way = vu0_scale_xyz(way, vu0_float_x(rate));
        way = vu0_scale_xyz(way, vu0_float_x(inverse));
        speed = way;
        set_w(&speed, vu0_w_bits(0x3DCCCCCD));
        drag = 0;
        slow = vu0_set_w(slow, vu0_w_bits(0x3F547AE1));
        drag = slow;
        color = func_00453C68(0x10FF6020, 0x20FF6020, func_004725D8(0.0f, 1.0f));
        func_L00_006093E8(&spot, &speed, &drag, color, color, delay, life, fade, 0x1003E);
    }
}
