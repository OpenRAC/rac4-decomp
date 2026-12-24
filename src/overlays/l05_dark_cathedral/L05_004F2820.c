/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    f32 f24;
} Limits;

typedef struct {
    u8 pad0[0xE0];
    vu0_q position;
    u8 padF0[0x4A0 - 0xF0];
    s32 f4A0;
} Target;

typedef struct {
    u8 pad0[0x460];
    f32 distance;
    f32 yaw;
    f32 pitch;
    u8 pad46C[4];
    Target *target;
    s32 f474;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby4F2820;

extern Limits *func_L05_004F2B90(Moby4F2820 *);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B58(f32, f32);

static __inline__ f32 vu0_word_x(vu0_q v) {
    f32 x;

    __asm__("qmfc2 %0, %1" : "=r"(x) : "j"(v));
    return x;
}

static __inline__ vu0_q length_xyz(vu0_q v) {
    vu0_q saved[2];
    vu0_q product = vu0_square(v);

    return vu0_sqrt_into(vu0_sum_xyz(product, vu0_ones()), saved, product);
}

static __inline__ vu0_q length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved);
}

/* Measures the target's distance and the yaw and pitch towards it, limited per the current limits. */
void func_L05_004F2820(Moby4F2820 *moby) {
    vu0_q delta;
    Vars *vars = moby->vars;
    Limits *limits;
    f32 y;

    vars->f474 = vars->target->f4A0;
    limits = func_L05_004F2B90(moby);
    delta = vu0_sub_xyz(moby->position, vars->target->position);
    vu0_store_x(&vars->distance, length_xyz(delta));
    y = vec_y(delta);
    vars->yaw = func_00453B58(func_004539F0(vu0_word_x(delta), y), limits->f20);
    vars->pitch = func_00453B58(func_004539F0(vu0_read_x(length_xy(delta)), vec_z(delta)), limits->f24);
}
