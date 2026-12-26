/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} Class;

typedef struct {
    vu0_q velocity;
    s16 kind;
    s16 f12;
    void *owner;
    s32 f18;
    s32 f1C;
    f32 scale;
    void *target;
    f32 f28;
    f32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
} Shot1b1ePvars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[4];
    Class *class_data;
    u8 pad28[0xC];
    u16 mode_bits;
    u8 pad36[0x3A];
    f32 draw_scale;
    u8 pad74[0x38];
    Shot1b1ePvars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad00[0x10];
    s32 f10;
    u8 pad14[0x24];
    u8 f38;
} Body;

extern Moby *moby_spawn_pal(s32, s32);
extern void moby_copy_placement(void *object, void *owner);
extern Body *moby_get_damage_vars_pal(void *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The rows of a basis whose first row points along a direction and whose third stays near the old one. */
static __inline__ void point_along(Moby *moby, const vu0_q *direction) {
    vu0_q forward = *direction;
    vu0_q *basis;
    vu0_q side, up;

    forward = unit_of(forward);
    basis = moby->basis;
    side = unit_of(vu0_cross_xyz(forward, basis[2], forward));

    up = side;
    vu0_cross_onto_slot(&up, forward);
    basis[0] = forward;
    basis[1] = side;
    basis[2] = up;
}

/* Creates shot moby 0x1B1E at a position, pointed along its velocity, and stores its owner,
   scale and kind. A target that accepts it is remembered for homing, probably. */
Moby *shot_1b1e_spawn(void *owner, vu0_q *position, vu0_q *velocity, s32 f18, s32 f1C, f32 scale, f32 f28, void *target, s32 kind, s32 f34, f32 f2C) {
    Moby *shot = moby_spawn_pal(0x1B1E, 0x80);

    if (shot != 0) {
        Shot1b1ePvars *vars = shot->vars;

        moby_copy_placement(shot, owner);
        shot->position = *position;
        point_along(shot, velocity);
        vars->velocity = *velocity;
        vars->kind = (kind * 5 + 2) / 6;
        vars->owner = owner;
        vars->f18 = f18;
        vars->f1C = f1C;
        vars->f28 = f28;
        vars->f2C = f2C;
        vars->f34 = f34;
        vars->f12 = 0;
        vars->scale = scale;
        vars->f38 = 0;
        if (target != 0) {
            Body *body = moby_get_damage_vars_pal(target);

            shot->mode_bits |= 0x100;
            if (body != 0) {
                body->f10 |= 0x80;
                if (body->f38) {
                    vars->target = 0;
                } else {
                    vars->target = target;
                }
            }
        }
        shot->draw_scale = shot->class_data->scale * scale;
    }
    return shot;
}
