/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xAC];
    u8 settled;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x30];
    vu0_q up;
    u8 padF0[0x10];
} Moby;

extern Moby *D_00222E14;
extern s32 D_0021DE40;
extern vu0_q D_00239860[];

extern s32 func_004416B0(vu0_q *, vu0_q *, s32, s32, s32);
extern vu0_q func_00475FC0(vu0_q, vu0_q, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;
    vu0_q *p = &r;

    *p = v;
    vu0_normalize_sum(p, vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()));
    return r;
}

static __inline__ f32 distance_sq(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q delta = vu0_sub_xyz(a, b);

    saved[0] = vu0_sum_lo_xyz(vu0_mul(delta, delta), vu0_ones());
    return vu0_read_x(saved[0]);
}

static __inline__ s32 less(f32 a, f32 b) {
    return a < b;
}

/* Lets an object sink onto the ground below it. Returns whether it still moves; one that rests is only looked at
   again every 45 frames. */
s32 func_L01_00470118(Moby *moby) {
    vu0_q start, end, up;
    Vars *vars = moby->vars;

    if (vars->settled) {
        if (((moby - D_00222E14) + D_0021DE40) % 45 == 0) {
            vars->settled = 0;
        }
        if (vars->settled) {
            return 0;
        }
    }
    up = unit_of(moby->up);
    start = vu0_add_xyz(moby->position, vu0_scale_xyz(up, vu0_lit_x(0.1f)));
    end = vu0_sub_xyz(moby->position, vu0_scale_xyz(up, vu0_lit_x(1.0f)));
    if (!func_004416B0(&start, &end, 2, 0, 0) || (s8)less(0.0001f, distance_sq(moby->position, D_00239860[0]))) {
        end = vu0_sub_xyz(moby->position, vu0_scale_xyz(up, vu0_lit_x(3.0f)));
        if (func_004416B0(&start, &end, 2, 0, 0)) {
            moby->position = func_00475FC0(moby->position, D_00239860[0], 0.4f);
        } else {
            moby->position = vu0_add_xyz(moby->position, vu0_scale_xyz(up, vu0_lit_x(-0.05f * 1.2f)));
        }
        return 1;
    }
    vars->settled = 1;
    return 0;
}
