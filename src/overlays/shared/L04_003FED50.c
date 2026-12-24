/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 pad20[0x30];
    vu0_q f50;
    u8 pad60[0x20];
    f32 f80;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
    u8 padB0[0xF4 - 0xB0];
    f32 fF4;
} Moby;

extern f32 func_00473C78(f32);

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* x kept between 0 and 1. */
static __inline__ f32 unit(f32 x) {
    x = x > 1.0f ? 1.0f : x;
    return x < 0.0f ? 0.0f : x;
}

/* Bends the two joints of an arm and its head one after the other while its timer runs from 0 to 1. */
void func_L04_003FED50(Moby *moby) {
    Vars *vars = moby->vars;
    f32 time;

    time = func_00473C78(unit(ratio(vars->f80, 0.1f)));
    vars->f10 = vu0_axis_quat_of(1, time * -0.61086524f);
    time = func_00473C78(unit(ratio(vars->f80 - 0.1f, 0.2f)));
    vars->f50 = vu0_axis_quat_of(1, time * 2.0943952f);
    moby->fF4 = func_00473C78(unit(ratio(vars->f80 - 0.3f, 0.7f))) * -1.3089969f;
}
