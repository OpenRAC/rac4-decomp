/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

/* What the object keeps for itself. */
typedef struct {
    vu0_q point;   /* its resting place, which sinks */
    vu0_q way;     /* the way it leans */
    vu0_q heading; /* the way it faces */
    vu0_q drift;
    s32 timer;
    f32 period;
    f32 reach;
    f32 phase;
    f32 swing;
    f32 fall;
    f32 ground;
} Vars;

/* An object. */
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    u8 pad24[0x34 - 0x24];
    u16 flags;
    u8 pad36[0xAC - 0x36];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern s32 D_00222418[2];
extern vu0_q D_0023FE60;

extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern s32 timer_tick_pal(s32 *);
extern f32 math_sin(f32);
extern f32 math_atan2_pal(f32, f32);
extern void moby_delete_pal(Moby *);
extern f32 rand_range_pal(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern f32 angle_wrap(f32);
extern void moby_draw_front_glow_l06(Moby *);

/* Says once for each state that it is new. */
static __inline__ s32 first(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Lowers a point. */
static __inline__ void lower(vu0_q *point, f32 height) {
    *point = vu0_set_z(*point, vu0_float_x(vec_z(*point) - height));
}

/* Makes the basis of an object from its angles. */
static __inline__ void euler_basis(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    moby->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    moby->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* An object that sways along an arc and drifts as it sinks, then lies down, fades and is removed. */
void func_L06_003D0850(Moby *moby) {
    Vars *vars = moby->vars;
    f32 now;

    if (moby->state != 0) {
        callback_list_append_pal(D_00222418, moby_draw_front_glow_l06, moby);
    }
    switch (moby->state) {
    case 0:
        moby->flags |= 0x800;
        moby->angle[2] = math_atan2_pal(vec_x(vars->heading), vec_y(vars->heading));
        moby->angle[1] = 3.1415927f;
        func_00474368(moby, 1, -1);
        break;
    case 1:
        vars->point = vu0_add_xyz(vu0_scale_xyz(vars->way, vu0_float_x(-vars->reach)), moby->position);
        lower(&vars->point, vars->reach * 0.5f);
        vars->phase = 3.1415927f / (vars->period + vars->period);
        vars->swing = 1.5707964f;
        func_00474368(moby, 2, -1);
        break;
    case 2: {
        f32 turn, wave, bend, offset, blow, ground;
        s32 done;

        if (first(moby)) {
            vars->timer = 375;
            vars->ground = collision_ground_height(moby->position, 0, 0, 0.5f, 32.0f) + 0.1f;
        }
        lower(&vars->point, vars->fall);
        turn = angle_wrap(vars->phase * vars->period);
        wave = math_sin(turn);
        bend = vars->reach * ((wave >= 0.0f ? sqrt_asm(wave) : -sqrt_asm(-wave)) + wave * 3.0f) * 0.25f;
        offset = vars->reach * wave * wave * (vars->swing / 1.5707964f) * 0.5f;
        moby->angle[1] = -(vars->swing * wave + 1.5707964f);
        blow = rand_range_pal(0.2f, 1.0f);
        vars->point = vu0_add_xyz(vars->point, vu0_scale_xyz(vars->drift, vu0_float_x(blow)));
        moby->position = vu0_add_xyz(vars->point, vu0_scale_xyz(D_0023FE60, vu0_float_x(offset)));
        moby->position = vu0_add_xyz(moby->position, vu0_scale_xyz(vars->way, vu0_float_x(bend)));
        if (fabs_asm(turn) < 0.1f) {
            vars->swing = rand_range_pal(30.0f, 60.0f) * 0.017453292f;
        }
        done = 0;
        ground = vars->ground;
        now = ((f32 *)&moby->position)[2];
        if (now < ground || timer_tick_pal(&vars->timer)) {
            done = 1;
        }
        if ((u8)done) {
            func_00474368(moby, 3, -1);
        }
        break;
    }
    case 3:
        if (first(moby)) {
            vars->timer = 50;
        }
        now = moby->angle[1];
        moby->angle[1] = (now + 1.5707964f) * 0.94f - 1.5707964f;
        moby->alpha = (s32)(vars->timer / 50.0f * 80.0f);
        if (timer_tick_pal(&vars->timer)) {
            moby_delete_pal(moby);
            return;
        }
        break;
    }
    euler_basis(moby, moby->angle);
    vars->phase += 1.0f;
}
