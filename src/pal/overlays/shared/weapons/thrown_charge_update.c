/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x32];
    u8 f46;
} ChargeMobyClass;

typedef struct {
    u8 pad0[0x60];
    vu0_q speed;
    vu0_q goal;
    s32 hits;
    f32 gravity;
    s32 frames_left;
    Moby *owner;
    u8 pad90[0xC];
    f32 damage;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    ChargeMobyClass *model;
    u8 pad28[0x42];
    u16 age;
    u8 pad6C[0x2C];
    s32 solid;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[8];
    s32 parent;
    u8 padBC[4];
    vu0_q axes[3];
    f32 fF0;
    f32 pitch;
};

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[0x24];
    vu0_q normal;
} Contact;

extern Contact trace_result;
extern s32 draw_callbacks;
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern s32 coll_sphere_push(vu0_q *, f32, s32, Moby *);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern s32 timer_tick_pal(s32 *);
extern f32 angle_add_pal(f32, f32);
extern void moby_delete_pal(Moby *);
extern f32 rand_range_pal(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern void shadow_blob_add(Moby *, f32, f32);
extern void moby_update_tint(Moby *, s32);
extern s32 func_00478000(Moby *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);
extern void func_L01_00444FF8(Moby *, s32);
extern Moby *moby_1c9e_spawn(s32, vu0_q *, f32, f32, s32, f32, f32, f32, u8, u8, s16, s16, vu0_q *);
extern void thrown_charge_draw_flashes(Moby *);
extern void thrown_charge_explosion_effects(Moby *, vu0_q, vu0_q);
extern void thrown_charge_draw_glow_squares(Moby *);
extern void dome_blast_spawn(vu0_q *, f32, f32, vu0_q *, f32, vu0_q *, f32, f32, s32, s32, s32, s32, s32, s32, s32, u8);

/* Squared distance between two points on the ground plane. */
static __inline__ f32 flat_square(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q v = vu0_sub_xyz(a, b);
    vu0_q sum = vu0_sum_xy(vu0_square(v));

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Whether a is less than b. */
static __inline__ s32 below(f32 a, f32 b) {
    return a < b;
}

/* Moves a point by one step. */
static __inline__ void step(vu0_q *v, const vu0_q *by) {
    *v = vu0_add_xyz(*v, *by);
}

/* Turns the speed back from a surface. */
static __inline__ void bounce(Vars *vars, const vu0_q *normal) {
    vars->speed = vector_reflect_off_plane(vars->speed, *normal);
}

/* Flies a thrown charge: it spins and falls, bounces off what it hits, and bursts when its time is up. */
void thrown_charge_update(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q last_position;
    s32 ignore_owner;
    vu0_q *position;

    shadow_blob_add(moby, 0.5f, 0.0f);
    moby_update_tint(moby, 0);
    if (vars->hits != 0 && vars->frames_left < 62 && moby->state != 1) {
        callback_list_append_pal(&draw_callbacks, thrown_charge_draw_glow_squares, moby);
    }
    if (vars->hits == 0) {
        callback_list_append_pal(&draw_callbacks, thrown_charge_draw_flashes, moby);
    }
    switch (moby->state) {
    case 0:
        ignore_owner = 0;
        if (vars->owner != NULL) {
            ignore_owner = vars->owner->solid != 0;
        }
        position = &moby->position;
        moby->fF0 = angle_add_pal(moby->fF0, 0.08377581f);
        moby->pitch = angle_add_pal(moby->pitch, 0.22689281f);
        last_position = moby->position;
        step(&moby->position, &vars->speed);
        vars->speed = vu0_add_z(vars->speed, vu0_float_x(-vars->gravity));
        if (ignore_owner) {
            vars->owner->solid = 0;
        }
        if (coll_test_line(&last_position, position, 0, moby, 0) != 0) {
            if (vars->hits != 0) {
                bounce(vars, &trace_result.normal);
                if (vars->hits != 0) {
                    vars->speed = vu0_scale_xyz(vars->speed, vu0_const_x(0x3F000000));
                } else {
                    vars->speed = vu0_scale_xyz(vars->speed, vu0_const_x(0x3F19999A));
                }
            } else if (trace_result.moby != NULL) {
                func_L01_00444FF8(moby, 1);
            } else {
                vars->frames_left = vars->frames_left > 100 ? 100 : vars->frames_left;
                bounce(vars, &trace_result.normal);
                vars->speed = vu0_scale_xyz(vars->speed, vu0_const_x(0x3F19999A));
            }
        }
        if (ignore_owner) {
            vars->owner->solid = vars->owner->model->f10;
        }
        if (vars->hits == 0 && coll_sphere_push(position, 1.5f, 0, vars->owner) != 0 && trace_result.moby != NULL
            && func_00478000(trace_result.moby) == 0 && trace_result.moby != NULL && trace_result.moby->model != NULL
            && trace_result.moby->model->f46 == 5) {
            func_L01_00444FF8(moby, 1);
        }
        if (timer_tick_pal(&vars->frames_left) != 0) {
            func_L01_00444FF8(moby, 1);
        }
        if (moby->age >= 9 && (u8)below(flat_square(vars->goal, last_position), flat_square(vars->goal, moby->position))) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 1:
        if (vars->hits != 0) {
            dome_blast_spawn(&moby->position, rand_range_pal(0.017453294f, 0.03490659f), 0.09f, &moby->position, 5.0f, &vars->speed, 1.5f,
                              vars->damage, 0x18, 0x41, 0x1AFF2020, 0x1AFF2020, 0xFF2020, 0xFF2020, 0x64, 0);
        } else {
            moby_1c9e_spawn(moby->parent, &moby->position, 1.0f, 2.0f, 0x100, vars->damage, 1.0f, 14.6f, 0x7F, 0, 100, 150, NULL);
            thrown_charge_explosion_effects(moby, moby->axes[0], moby->axes[2]);
        }
        sound_play_moby_pal(0, 0, moby);
        moby_delete_pal(moby);
        return;
    }
    moby->age++;
}
