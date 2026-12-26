/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad000[0x250];
    vu0_q velocity;
} Body;

typedef struct {
    u8 pad000[0x170];
    Body *body;
    u8 pad174[0x1E8 - 0x174];
    f32 left_wing_angle;
    f32 right_wing_angle;
    u8 pad1F0[0x40];
    vu0_q left_wing_turn;
    u8 pad240[0x30];
    vu0_q right_wing_turn;
} Vars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q fC0;
    u8 padD0[0x10];
    vu0_q up_direction;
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
void winged_vehicle_tilt_wings(Moby *moby) {
    Vars *vars = moby->vars;
    Body *body = vars->body;
    f32 left;
    f32 right;
    s32 vf15;

    if (moby->state != 4 && moby->state != 5) {
        left = 0.17453292f;
        right = -0.17453292f;
    } else {
        f32 side = smaller(ratio(fabs_asm(dot(body->velocity, moby->fC0)), 0.48000002f), 1.0f);
        f32 up = dot(body->velocity, moby->up_direction) * 4.0f;
        f32 lean = side * 0.5235988f - up;

        {
            f32 base = -moby->fF0;
            left = base + lean;
            right = base - lean;
        }
        limit(&left);
        limit(&right);
    }
    vars->left_wing_angle += (left - vars->left_wing_angle) * 0.15144481f;
    vars->right_wing_angle += (right - vars->right_wing_angle) * 0.15144481f;
    vars->left_wing_turn = vu0_turn_axis(0, vars->left_wing_angle, vf15);
    vars->right_wing_turn = vu0_turn_axis(0, vars->right_wing_angle, vf15);
}
