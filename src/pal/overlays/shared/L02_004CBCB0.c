/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"

typedef struct {
    u8 pad000[0x250];
    vu0_q f250;
} Body;

typedef struct {
    u8 pad000[0x170];
    Body *f170;
    u8 pad174[0x1E8 - 0x174];
    f32 f1E8;
    f32 f1EC;
    u8 pad1F0[0x40];
    vu0_q f230;
    u8 pad240[0x30];
    vu0_q f270;
} Vars;

typedef struct {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q fC0;
    u8 padD0[0x10];
    vu0_q fE0;
    f32 fF0;
} Moby;

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 smaller(f32 a, f32 b) {
    return a > b ? b : a;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

/* Keeps *x between -50 and 30 degrees. */
static __inline__ void limit(f32 *x) {
    *x = smaller(*x, 0.5235988f);
    *x = larger(*x, -0.87266463f);
}

/* Tilts the two wings of a flyer by the way its body leans; in two of its states they go 10 degrees up and down. */
void func_L02_004CBCB0(Moby *moby) {
    Vars *vars = moby->vars;
    Body *body = vars->f170;
    f32 left;
    f32 right;
    s32 vf15;

    if (moby->f20 != 4 && moby->f20 != 5) {
        left = 0.17453292f;
        right = -0.17453292f;
    } else {
        f32 side = smaller(ratio(fabs_asm(dot(body->f250, moby->fC0)), 0.48000002f), 1.0f);
        f32 up = dot(body->f250, moby->fE0) * 4.0f;
        f32 lean = side * 0.5235988f - up;

        {
            f32 base = -moby->fF0;
            left = base + lean;
            right = base - lean;
        }
        limit(&left);
        limit(&right);
    }
    vars->f1E8 += (left - vars->f1E8) * 0.15144481f;
    vars->f1EC += (right - vars->f1EC) * 0.15144481f;
    vars->f230 = vu0_turn_axis(0, vars->f1E8, vf15);
    vars->f270 = vu0_turn_axis(0, vars->f1EC, vf15);
}
