/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x46];
    u8 kind;
} Info;

typedef struct {
    u8 pad0[0x60];
    vu0_q velocity;
    s32 f70;
    f32 gravity;
    s32 life_frames;
    void *f7C;
    u8 pad80[0x8C - 0x80];
    f32 f8C;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Info *model_class;
    u8 pad28[0xAC - 0x28];
    Vars *pvars;
    u8 padB0[0xF0 - 0xB0];
    f32 roll;
    f32 fF4;
} Object;

typedef struct {
    u8 pad0[0x18];
    Object *moby;
} Hit;

extern Hit trace_result;
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 coll_sphere_push(vu0_q *, f32, s32, void *);
extern s32 timer_tick_pal(s32 *);
extern f32 angle_add_pal(f32, f32);
extern void moby_delete_pal(Object *);
extern void moby_update_tint(Object *, s32);
extern s32 moby_is_crate(Object *);
extern s32 sound_play_moby_pal(s32, s32, Object *);
extern void falling_charge_set_state(Object *, s32);
extern void *ground_blast_spawn(vu0_q *, vu0_q *, s32, s32, f32, vu0_q *, s32, s32);

/* Updates a falling charge: it tumbles and falls until it meets something, a target or its time limit, then sends out its shot. */
void falling_charge_update(Object *self) {
    Vars *vars = self->pvars;

    moby_update_tint(self, 0);
    switch (self->state) {
    case 0: {
        vu0_q from[1];
        vu0_q *place = &self->position;

        self->roll = angle_add_pal(self->roll, 0.08377581f);
        self->fF4 = angle_add_pal(self->fF4, 0.22689281f);
        from[0] = self->position;
        self->position = vu0_add_xyz(self->position, vars->velocity);
        vars->velocity = vu0_add_z(vars->velocity, vu0_float_x(-vars->gravity));
        if (coll_test_line(from, &self->position, 2, self, 0) != 0) {
            falling_charge_set_state(self, 1);
        } else {
            if (vars->f70 == 0 && coll_sphere_push(&self->position, 1.5f, 0, vars->f7C) != 0 && trace_result.moby != NULL &&
                moby_is_crate(trace_result.moby) == 0 && trace_result.moby != NULL && trace_result.moby->model_class != NULL &&
                trace_result.moby->model_class->kind == 5) {
                falling_charge_set_state(self, 1);
            }
            if (timer_tick_pal(&vars->life_frames) != 0) {
                falling_charge_set_state(self, 1);
            }
        }
        break;
    }
    case 1: {
        struct {
            vu0_q direction;
            vu0_q start;
        } shot;

        shot.start = shot.direction = vu0_pack(vu0_xy_zero(), vu0_zw_const(0x3F800000));
        ground_blast_spawn(&self->position, &shot.start, 0, 0, vars->f8C, &shot.direction, 1, 1);
        sound_play_moby_pal(0, 0, self);
        moby_delete_pal(self);
        break;
    }
    }
}
