/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q first_joint_turn;
    u8 pad20[0x30];
    vu0_q second_joint_turn;
    u8 pad60[0x20];
    f32 open_fraction;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
    u8 padB0[0xF4 - 0xB0];
    f32 pitch;
} Moby;

extern f32 math_ease_cosine(f32);

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* x kept between 0 and 1. */
static __inline__ f32 unit(f32 x) {
    x = x > 1.0f ? 1.0f : x;
    return x < 0.0f ? 0.0f : x;
}

/* Bends the two joints of an arm and its head one after the other while its timer runs from 0 to 1. */
void jointed_arm_bend(Moby *moby) {
    Vars *vars = moby->vars;
    f32 eased;

    eased = math_ease_cosine(unit(ratio(vars->open_fraction, 0.1f)));
    vars->first_joint_turn = vu0_axis_quat_of(1, eased * -0.61086524f);
    eased = math_ease_cosine(unit(ratio(vars->open_fraction - 0.1f, 0.2f)));
    vars->second_joint_turn = vu0_axis_quat_of(1, eased * 2.0943952f);
    moby->pitch = math_ease_cosine(unit(ratio(vars->open_fraction - 0.3f, 0.7f))) * -1.3089969f;
}
