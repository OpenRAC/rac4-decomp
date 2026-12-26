/* cflags: -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[8];
    f32 progress;
    s32 count;
    u8 pad10[8];
    f32 f18;
    f32 f1C;
    u8 pad20[0x10];
    s32 f30;
    u8 reverse;
    u8 pad35[3];
    Moby *extras[4];
} BoneEffectVars;

struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    u8 pad24[0xE];
    s16 f32_;
    u16 flags;
    u8 pad36[0x76];
    BoneEffectVars *vars;
    u8 padB0[8];
    Moby *target;
};

extern s32 draw_camera;
extern s32 bone_effect_is_target_gone_or_accepted(Moby *);
extern void bone_effect_update_bounds(Moby *, BoneEffectVars *);
extern void bone_effect_throw_hit_pieces(Moby *, BoneEffectVars *);
extern s32 effect_sphere_is_visible(void *, vu0_q *, f32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_delete(Moby *);

/* a divided by b; a call of its own, so that -ffast-math does not fold a constant b into the next factor. */
static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* Stores pos raised by height. */
static __inline__ void raise_point(vu0_q *point, vu0_q pos, f32 height) {
    *point = vu0_add_xyz(pos, vu0_join(vu0_xy_const(0, 0), vu0_z_float(height)));
}

/* Update of the effect that brings the target moby in: state 1 waits, state 2 fades the target and its extra mobys in (or out), state 3 lets the effect die down and then removes it. */
void bone_effect_update(Moby *moby) {
    BoneEffectVars *vars;
    Moby *target;
    Moby *extra;
    vu0_q point;
    s32 visible;
    s32 j, k, l;
    s32 alpha;
    f32 progress;
    f32 radius;

    if (bone_effect_is_target_gone_or_accepted(moby)) {
        moby_delete(moby);
        return;
    }
    vars = moby->vars;
    moby->pos = moby->target->pos;
    radius = (vars->f1C > vars->f18 ? vars->f1C : vars->f18) * 0.5f;
    raise_point(&point, moby->target->pos, vars->f1C * 0.5f);
    visible = effect_sphere_is_visible(&draw_camera, &point, moby->target->f32_, radius) != -1;
    target = moby->target;
    if (target == 0 || target->state == 0xFE || target->state == 0xFD || (target->flags & 2)) {
        moby_delete(moby);
        return;
    }
    for (j = 0; j < vars->count; j++) {
        extra = vars->extras[j];
        if (extra != 0) {
            if (extra->state == 0xFE) {
                vars->extras[j] = 0;
            } else if (extra->state == 0xFD) {
                vars->extras[j] = 0;
            }
        }
    }
    switch (moby->state) {
    case 1:
        vars->progress += 0.05000000447f;
        if (vars->progress >= 1.0f) {
            vars->progress = 0.0f;
            moby_set_state(moby, 2, -1);
        } else if (visible) {
            bone_effect_update_bounds(moby, vars);
            return;
        }
    case 2:
        vars->progress += 0.025000002f;
        if (vars->progress >= 1.0f) {
            if (vars->reverse) {
                moby->target->alpha = 0;
            } else {
                moby->target->alpha = 0x80;
            }
            for (k = 0; k < vars->count; k++) {
                extra = vars->extras[k];
                if (extra != 0) {
                    if (vars->reverse) {
                        extra->alpha = 0;
                    } else {
                        extra->alpha = 0x80;
                    }
                }

            }
            vars->progress = 0.0f;
            moby_set_state(moby, 3, -1);
            goto state3;
        }
        progress = vars->progress;
        if (progress <= 0.1f) {
            alpha = 0;
        } else if (1.0f <= progress) {
            alpha = 0x80;
        } else {
            alpha = ratio(progress - 0.1f, 0.9f) * 128.0f;
        }
        if (vars->reverse) {
            alpha = 0x80 - alpha;
        }
        moby->target->alpha = alpha;
        for (l = 0; l < vars->count; l++) {
            extra = vars->extras[l];
            if (extra != 0) {
                extra->alpha = alpha;
            }
        }
        if (visible) {
            bone_effect_throw_hit_pieces(moby, vars);
        } else {
            vars->f30 = 0;
        }
        return;
    case 3:
    state3:
        vars->progress += 0.05000000447f;
        if (vars->progress >= 1.0f) {
            moby_delete(moby);
            return;
        }
        if (visible) {
            bone_effect_throw_hit_pieces(moby, vars);
        } else {
            vars->f30 = 0;
        }
        return;
    }
}
