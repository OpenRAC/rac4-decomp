/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    s32 unk0[4];
    s32 owner;
    s32 flags;
    u8 kind;
    u8 effect;
    u16 source;
    s32 unk1C[5];
} DamageRecord;

typedef struct Moby Moby;

typedef struct {
    vu0_q velocity;
    f32 speed;
    f32 distance;
    f32 damage;
    s32 damage_flags;
    s32 age;
    Moby *owner;
} Vars;

typedef struct {
    u8 pad0[0x10];
    s32 value;
} Source;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Source *source;
    u8 pad28[0x70];
    s32 target;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[0xC];
    u16 class_id;
    u8 padBE[2];
    vu0_q side;
    vu0_q along;
    vu0_q up;
};

typedef struct {
    u8 pad0[0x5C];
    Moby *moby;
} Object;

typedef struct {
    u8 pad0[0x20];
    vu0_q position;
} Hit;

extern u8 draw_callbacks[4];
extern Hit D_L01_00242440;

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern void moby_delete_pal(void *);
extern void func_00474368(void *, s32, s32);
extern void damage_record_init_pal(void *, void *, s32, f32, vu0_q);
extern void moby_damage_sphere(void *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern void *moby_get_motion_vars_pal(void *);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern s32 coll_test_sphere(vu0_q *, s32, void *, void *, f32);
extern void tracer_shot_spawn_burst(vu0_q *, f32, s32, s32, s32, s32, s32);
extern void tracer_shot_draw_callback(void *);

/* Stores a vector. */
static __inline__ void set_vec(vu0_q *out, vu0_q v) {
    *out = v;
}

/* v scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    set_vec(&r, v);
    vu0_normalize(&r);
    return r;
}

/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/* A vector turned around an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;

    axis_quat(&quat, axis, angle);
    *out = vu0_spin_back(in, vu0_scale(quat, vu0_root2_x()));
}

/* Damages everything within a radius of a point. */
static __inline__ void blast(vu0_q *position, s32 flags, void *skip, void *damage, f32 radius) {
    player_mobys_restore_collision_except(-1);
    coll_test_sphere(position, flags, skip, damage, radius);
    player_mobys_clear_collision();
}

/* Moves a bolt, damages what it hits apart from its owner and what the owner rides, bursts at the end and removes it after a while. */
void tracer_shot_bolt_update(Moby *moby) {
    Vars *vars = moby->vars;

    {
        DamageRecord hit;
        struct {
            vu0_q position;
        } next;

        switch (moby->state) {
        case 0: {
            vu0_q push;
            s32 held;
            s32 ridden;
            Object *object;

            if (++vars->age >= 0x3A) {
                moby_damage_sphere(moby, moby->position, vars->damage_flags, 0, 0.6f, vars->damage, 0.0f, 1, 0);
                func_00474368(moby, 1, -1);
                return;
            }
            vars->distance += vars->speed;
            next.position = vu0_add_xyz(moby->position, vars->velocity);
            push = vu0_set_w(vu0_resize_copy(vars->velocity, 2.0f), vu0_w_bits(0x45AFDF66));
            damage_record_init_pal(&hit, moby, vars->damage_flags, vars->damage, push);
            hit.source = moby->class_id;
            hit.owner = (s32)vars->owner;
            hit.effect = 1;
            hit.kind = 0;
            held = 0;
            if (vars->owner) {
                held = vars->owner->target != 0;
            }
            ridden = 0;
            object = moby_get_motion_vars_pal(vars->owner);
            if (vars->owner && object && object->moby) {
                ridden = object->moby->target != 0;
            }
            if (held) {
                vars->owner->target = 0;
            }
            if (ridden) {
                object->moby->target = 0;
            }
            if (coll_test_line(&moby->position, &next.position, 0, moby, &hit)) {
                hit.flags = 0x800;
                blast(&D_L01_00242440.position, 0, moby, &hit, 1.0f);
                func_00474368(moby, 1, -1);
            }
            if (held) {
                vars->owner->target = vars->owner->source->value;
            }
            if (ridden) {
                object->moby->target = object->moby->source->value;
            }
            moby->position = next.position;
            break;
        }
        case 1:
            tracer_shot_spawn_burst(&moby->position, 4.95f, 0x80130556, 0x809E3ABF, 0x64FFFFFF, 0x507030FF, 0x320000FF);
            moby_delete_pal(moby);
            return;
        }
    }
    turn_about(&moby->up, moby->up, moby->along, 0.0f);
    turn_about(&moby->side, moby->side, moby->along, 0.0f);
    callback_list_append_pal(draw_callbacks, tracer_shot_draw_callback, moby);
}
