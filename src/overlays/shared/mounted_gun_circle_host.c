/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xF8];
    f32 fF8;
} Host;

typedef struct {
    u8 pad0[0x10];
    Host *host;
} Link;

typedef struct {
    u8 pad0[0x160];
    vu0_q f160;
    u8 pad170[0x1D8 - 0x170];
    void *f1D8;
    f32 f1DC;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern Link *moby_pvar_header_word0c(void *);
extern void moby_get_aim_point(void *, void *, s32);
extern f32 math_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 lerp_float(f32, f32, f32);
extern vu0_q vector_limit_length_xy(vu0_q, f32);

/* The length of a vector's x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root;
    vu0_q sum;

    sum = vu0_mul(v, v);
    sum = vu0_sum_xy(sum);
    root = vu0_sqrt(sum, saved);
    return vu0_read_x(root);
}

/* A vector of a length at an angle, flat. */
static __inline__ vu0_q flat(f32 angle, f32 length) {
    f32 pair[2];
    f32 s, c;
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    s = length * pair[0];
    c = length * pair[1];
    return vu0_pack(vu0_pair_floats(c, s), vu0_pair_const(0, 0));
}

/* Steers round its host: a unit direction towards the next point of a circle of 12 units, turning to the side it drifts to. */
void mounted_gun_circle_host(Moby *moby) {
    vu0_q center;
    Vars *vars = moby->vars;
    Host *host;
    vu0_q away;
    vu0_q way;
    f32 angle;
    f32 goal;
    f32 turn;
    f32 radius;
    f32 side;
    s32 vf15;

    host = moby_pvar_header_word0c(vars->f1D8)->host;
    moby_get_aim_point(host, &center, 0);
    away = vu0_to_quad(vu0_sub_xyz(moby->position, center));
    angle = math_atan2(vec_x(away), vec_y(away));
    vars->f1DC += vec_x(vu0_call_c88(angle_sub(angle, host->fF8) * 0.5f, vf15)) * 0.2f;
    vars->f1DC = vars->f1DC < 1.0f ? vars->f1DC : 1.0f;
    vars->f1DC = vars->f1DC > -1.0f ? vars->f1DC : -1.0f;
    side = 1.0f;
    if (vars->f1DC < 0.0f) {
        side = -1.0f;
    }
    goal = angle_add(host->fF8, side * 0.6981317f);
    turn = angle_sub(goal, angle);
    radius = 12.0f;
    if (fabs_asm(turn) > 0.08726646f) {
        radius = lerp_float(length_xy(away), 12.0f, 0.08726646f / fabs_asm(turn));
        turn = turn < 0.08726646f ? turn : 0.08726646f;
        turn = turn > -0.08726646f ? turn : -0.08726646f;
        goal = angle_add(angle, turn);
    }
    way = vu0_add_xyz(center, flat(goal, radius));
    way = vu0_sub_xyz(way, moby->position);
    vars->f160 = way;
    vars->f160 = vu0_set_z(vars->f160, vu0_const_x(0));
    vars->f160 = vector_limit_length_xy(vars->f160, 1.0f);
}
