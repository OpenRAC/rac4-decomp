/* cflags: -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x14];
    s32 state_frames;
    f32 f18;
    s32 f1C;
    s32 f20;
    u8 pad24[0x34 - 0x24];
    f32 f34;
} EnergyBallVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xAC - 0x21];
    EnergyBallVars *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
} EnergyBallMoby;

typedef struct {
    f32 value;
} Rate;

Rate D_L01_002214B0 = { 0.0f };
Rate D_L01_002214B4 = { 0.0f };
extern s32 D_L01_00222B98;
extern void ribbon_burst_init(EnergyBallMoby *);
extern void ribbon_burst_update(EnergyBallMoby *);
extern void energy_ball_draw_fading(void *);
extern void particle_ground_spray_spawn(EnergyBallMoby *);
extern void explosion_spawn_rings_and_shake(EnergyBallMoby *);
extern void moby_draw_fading_quads(void *);
extern void blast_smoke_spawn_level(EnergyBallMoby *);
extern EnergyBallMoby *sphere_hit_mobys[];
extern s32 coll_test_sphere(vu0_q *, f32, s32, EnergyBallMoby *, void *);
extern void moby_shock_start(EnergyBallMoby *, s32);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern s32 timer_tick_pal(s32 *);
extern s32 view_classify_sphere(vu0_q *, f32);
extern void moby_delete_pal(EnergyBallMoby *);
extern void func_00474368(EnergyBallMoby *, s32, s32);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);
extern s16 hero_held_class_id_pal(s32);

/* A time as a share of the whole. */
static __inline__ f32 share_of(f32 time, f32 whole) {
    return time / whole;
}

/* Tells whether the object is of one of the four classes that the last blow hits. */
static __inline__ s32 is_target(EnergyBallMoby *object) {
    s32 result;

    if (object == NULL) {
        return 0;
    }
    result = 0;
    if (object->fBC == 0x202A || object->fBC == 0x20EC || object->fBC == 0x2408 || object->fBC == 0x2722) {
        result = 1;
    }
    return result;
}

/* Runs the object's states: it closes in, bursts, throws sparks while it is in view, strikes what is near and goes away. */
void energy_ball_update(EnergyBallMoby *self) {
    EnergyBallVars *vars = self->fAC;
    vu0_q place;
    s32 count;
    s32 i;

    if (hero_held_class_id_pal(0) != 0) {
        platform_carry_point(&self->f10, &self->f10, 0);
    }
    switch (self->f20) {
    case 0:
        vars->f18 -= 0.13f;
        timer_tick_pal(&vars->state_frames);
        if (vars->state_frames >= 0x4C) {
            vars->f34 += 0.1f;
            callback_list_append_pal(&D_L01_00222B98, energy_ball_draw_fading, self);
        } else {
            func_00474368(self, 1, -1);
        }
        ribbon_burst_init(self);
        break;
    case 1:
        timer_tick_pal(&vars->state_frames);
        if (vars->state_frames >= 0x49) {
            particle_ground_spray_spawn(self);
        } else {
            explosion_spawn_rings_and_shake(self);
            func_00474368(self, 2, -1);
        }
        break;
    case 2:
        vars->f18 += 0.4f;
        D_L01_002214B0.value += 0.5f;
        D_L01_002214B4.value += 0.7f;
        vars->f18 = vars->f18 < 1.6f ? vars->f18 : 1.6f;
        ribbon_burst_update(self);
        timer_tick_pal(&vars->f1C);
        if (vars->f1C > 0) {
            place = self->f10;
            place = vu0_set_w(place, vu0_w_const(0x4000));
            if (view_classify_sphere(&place, 100.0f) != -1) {
                vars->f20 -= 4;
                if (vars->f20 < 0) {
                    vars->f20 = 0;
                }
                callback_list_append_pal(&D_L01_00222B98, moby_draw_fading_quads, self);
            }
            blast_smoke_spawn_level(self);
        } else {
            func_00474368(self, 3, -1);
        }
        break;
    case 3:
        count = coll_test_sphere(&self->f10, (1.0f - share_of(vars->f1C, 17.0f)) * 6.0f + 2.0f, 0, self, NULL);
        for (i = 0; i < count; i++) {
            if (is_target(sphere_hit_mobys[i])) {
                moby_shock_start(sphere_hit_mobys[i], 500);
            }
        }
        moby_delete_pal(self);
        break;
    }
}
