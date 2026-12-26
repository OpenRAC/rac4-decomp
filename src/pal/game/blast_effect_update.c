/* cflags: -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x54];
    s32 frame_count;
    f32 f58;
    s32 f5C;
    s32 f60;
    u8 pad64[8];
    f32 swell_radius;
    u8 pad70[4];
    f32 f74;
} BlastEffectVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    BlastEffectVars *pvars;
    u8 padB0[0xBE - 0xB0];
    u8 update_flags;
} Moby;

typedef struct {
    f32 value;
} Rate;

Rate D_0021E6E0 = { 0.0f };
Rate D_0021E6E4 = { 0.0f };
extern s32 D_00221318;
extern void effect_ribbon_init(Moby *);
extern void effect_ribbon_grow(Moby *);
extern void effect_glow_draw_callback(void *);
extern void effect_particle_spray(Moby *);
extern void explosion_shake_and_rings(Moby *);
extern void func_00424E88(void *);
extern void blast_collect_nearby_targets(Moby *);
extern void effect_hit_reached_targets(Moby *);
extern void blast_emit_smoke(Moby *);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern s32 timer_tick_pal(s32 *);
extern s32 view_classify_sphere(vu0_q *, f32);
extern void moby_delete_pal(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);
extern s16 hero_held_class_id_pal(s32);

/* Says once, on the first call, that the object starts its last part. */
static __inline__ s32 first_time(Moby *self) {
    if ((self->update_flags ^ 1) & 1) {
        self->update_flags |= 1;
        return 1;
    }
    return 0;
}

/* Runs the object's states: it closes in, bursts, throws sparks while it is in view, swells and goes away. */
void blast_effect_update(Moby *self) {
    BlastEffectVars *vars = self->pvars;
    vu0_q place;

    if (hero_held_class_id_pal(0) != 0) {
        platform_carry_point(&self->position, &self->position, 0);
    }
    switch (self->state) {
    case 0:
        vars->f58 -= 0.13f;
        timer_tick_pal(&vars->frame_count);
        if (vars->frame_count >= 0x4C) {
            vars->f74 += 0.1f;
            callback_list_append_pal(&D_00221318, effect_glow_draw_callback, self);
        } else {
            func_00474368(self, 1, -1);
        }
        effect_ribbon_init(self);
        break;
    case 1:
        timer_tick_pal(&vars->frame_count);
        if (vars->frame_count >= 0x49) {
            effect_particle_spray(self);
        } else {
            explosion_shake_and_rings(self);
            func_00474368(self, 2, -1);
        }
        break;
    case 2:
        vars->f58 += 0.4f;
        D_0021E6E0.value += 0.5f;
        D_0021E6E4.value += 0.7f;
        vars->f58 = vars->f58 < 1.6f ? vars->f58 : 1.6f;
        effect_ribbon_grow(self);
        timer_tick_pal(&vars->f5C);
        if (vars->f5C > 0) {
            place = self->position;
            place = vu0_set_w(place, vu0_w_const(0x4000));
            if (view_classify_sphere(&place, 100.0f) != -1) {
                vars->f60 -= 4;
                if (vars->f60 < 0) {
                    vars->f60 = 0;
                }
                callback_list_append_pal(&D_00221318, func_00424E88, self);
            }
            blast_emit_smoke(self);
        } else {
            func_00474368(self, 3, -1);
        }
        break;
    case 3:
        if (first_time(self)) {
            blast_collect_nearby_targets(self);
            vars->swell_radius = 0.3f;
        }
        if (vars->swell_radius > 20.0f) {
            func_00474368(self, 4, -1);
        }
        effect_hit_reached_targets(self);
        vars->swell_radius += 0.5f;
        break;
    case 4:
        moby_delete_pal(self);
        break;
    }
}
