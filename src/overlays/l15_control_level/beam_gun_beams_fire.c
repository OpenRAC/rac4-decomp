/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct Vars Vars;

struct Moby {
    f32 center[3];
    f32 radius;
    vu0_q position;
    u8 state;
    u8 pad21[0x69 - 0x21];
    u8 kind;
    u8 pad6A[0xAC - 0x6A];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[0xF8 - 0xBE];
    f32 yaw;
};

struct Vars {
    u8 pad0[0x5A];
    u8 damage;
    u8 pad5B[0x108 - 0x5B];
    Moby *body;
    u8 pad10C[0x1B4 - 0x10C];
    f32 power;
    u8 pad1B8[0x2B0 - 0x1B8];
    vu0_q ends[2];
    vu0_q normal;
    u8 pad2E0[0x340 - 0x2E0];
    vu0_q target;
    u8 pad350[0x368 - 0x350];
    Moby *beams[6];
};

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    s32 unk1C;
    vu0_q position;
    u8 pad30[0x10];
    vu0_q normal;
} Hit;

typedef struct {
    vu0_q shape;
    vu0_q place;
} Light;

typedef struct {
    u8 pad0[0x30];
} Damage;

/* The calls that move a beam. */
typedef struct {
    u8 pad0[8];
    void (*set_end)(Moby *, vu0_q *);
    void (*set_start)(Moby *, vu0_q *);
} BeamCalls;

/* The two ends of a beam. */
typedef struct {
    vu0_q *start;
    vu0_q *end;
} Pair;

typedef struct {
    Pair pair[6];
} Pairs;

s32 control_boss_light[1] = {0};
f32 control_boss_beam_aim_blend[1] = {0.0f};

extern s32 draw_callbacks[2];
extern s32 D_002224A0[2];
extern Hit collision_hit;
extern Light dynamic_lights[];
extern vu0_q beam_gun_first_arc_ends[2];
extern vu0_q beam_gun_second_arc_ends[2];
extern u8 control_boss_arc_style[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern void callback_list_append(void *, void (*)(void *), void *);
extern Moby *ribbon_moby_request_spawn(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, s32, s32);
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 angle_wrap_floor(f32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern s32 rand_int(s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern void damage_record_init(Damage *, Moby *, s32, vu0_q, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern BeamCalls *beam_gun_arcs_get_interface(s32, s32, s32 *);
extern void effect_spawn_spark_burst(void *, vu0_q, vu0_q, s32, f32, f32, f32, s32, s32, s32, s32);
extern void beam_gun_glow_draw(void *);

/* A direction on the ground at a length. */
static __inline__ vu0_q at_angle(f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_pack(vu0_pair_floats(pair[1] * length, pair[0] * length), vu0_pair_const(0, 0));
}

/* Whether the last hit was a live object of one of the two shielded classes. */
static __inline__ s32 hit_shield(Hit *hit) {
    Moby *moby = hit->moby;
    s32 valid = 0;

    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD && (moby->class_id == 0x186D || moby->class_id == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

/* Looks for a hit between two points; a shield that is up is told. */
static __inline__ s32 find_hit(vu0_q *from, vu0_q *to, s32 flags, void *skip, void *damage) {
    s32 hit;

    player_mobys_restore_collision_except(-1);
    hit = coll_test_line(from, to, flags, skip, damage);
    if (hit) {
        if (hit_shield(&collision_hit)) {
            Moby *shield = collision_hit.moby;

            if ((u8)(shield->state ^ 3) == 0) {
                moby_set_state(shield, 4, -1);
            }
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* A vector at a place in memory. */
static __inline__ vu0_q vec_at(const vu0_q *v) {
    return *v;
}

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* The middle of an object. */
static __inline__ vu0_q center_of(Moby *moby) {
    return vu0_pack(vu0_xy_floats(moby->center[0] * 0.0009765625f, moby->center[1] * 0.0009765625f),
                    vu0_z_float(moby->center[2] * 0.0009765625f));
}

/* The state of a beam. */
static __inline__ u8 state_of(const Moby *beam) {
    return beam->state;
}

/* The class of a beam. */
static __inline__ s16 class_of(const Moby *beam) {
    return beam->class_id;
}

/* Moves the start of a beam. */
static __inline__ void set_start(BeamCalls *calls, Moby *beam, vu0_q *at) {
    calls->set_start(beam, at);
}

/* Moves the end of a beam. */
static __inline__ void set_end(BeamCalls *calls, Moby *beam, vu0_q *at) {
    calls->set_end(beam, at);
}

/* The slot of a beam. */
static __inline__ Moby **beam_at(Vars *vars, s32 i) {
    return &vars->beams[i];
}

/* One pair of ends. */
static __inline__ Pair *pair_at(Pairs *pairs, s32 i) {
    return &pairs->pair[i];
}

/* The end of a beam at an angle of its swing round the target. */
static __inline__ vu0_q swung(vu0_q target, vu0_q aim, f32 angle) {
    return vu0_add_xyz(target, vu0_scale_xyz(aim, vu0_float_x(math_sin(angle) * 2.0f)));
}

/* The ends of all beams. */
static __inline__ Pairs pairs_of(vu0_q *left, vu0_q *right, vu0_q *ends) {
    Pairs table;

    table.pair[0].start = left;
    table.pair[0].end = &ends[0];
    table.pair[1].start = right;
    table.pair[1].end = &ends[1];
    table.pair[2].start = &beam_gun_second_arc_ends[0];
    table.pair[2].end = &beam_gun_second_arc_ends[1];
    table.pair[3].start = &beam_gun_second_arc_ends[0];
    table.pair[3].end = &beam_gun_second_arc_ends[1];
    table.pair[4].start = &beam_gun_first_arc_ends[0];
    table.pair[4].end = &beam_gun_first_arc_ends[1];
    table.pair[5].start = &beam_gun_first_arc_ends[0];
    table.pair[5].end = &beam_gun_first_arc_ends[1];
    return table;
}

/* Fires the two beams of the object: they swing round its target, stop at what they hit and are drawn as six strips (two in the
 * small form). offset and v are read before they are set, as on the disc: only their w is left. */
void beam_gun_beams_fire(Moby *moby, f32 power) {
    Vars *vars = moby->vars;
    vu0_q left, right, way, middle;
    vu0_q offset;
    s32 size;
    f32 angle;
    vu0_q v, aim, target;

    vars->power = power;
    if (control_boss_light[0] != 0) {
        Light *light = &dynamic_lights[control_boss_light[0]];

        light->shape = vu0_set_w(light->shape, vu0_w_const(0x3F00));
        light->place = moby->position;
        light->place = vu0_set_w(light->place, vu0_w_const(0x4170));
    }
    if (moby->kind == 3) {
        moby_joint_world_position(vars->body, 8, &left);
        moby_joint_world_position(vars->body, 9, &right);
        offset = vu0_set_xyz(offset, at_angle(moby->yaw, 2.0f));
        offset = vu0_add_z(offset, vu0_lit_x(-1.0f));
    } else {
        moby_joint_world_position(moby, 2, &left);
        moby_joint_world_position(moby, 3, &right);
        offset = vu0_set_xyz(offset, at_angle(moby->yaw, 1.0f));
        offset = vu0_add_z(offset, vu0_lit_x(-0.5f));
    }
    middle = vector_lerp(left, right, 0.5f);
    middle = vu0_add_xyz(middle, offset);
    target = vec_at(&vars->target);
    {
        Damage damage;
        s32 hit;
        f32 swing;
        f32 rise;

        aim = vu0_set_xyz(v, at_angle(moby->yaw, 1.0f));
        angle = angle_wrap_floor(power * 3.0f * 2.0f * 3.1415927f);
        way = aim;
        vu0_unit_xy(&way);
        way = vu0_set_z(way, vu0_lit_x(1.0f));
        damage_record_init(&damage, moby, 0x11, way, vars->damage);
        swing = (math_sin(angle) * 0.5f + 0.5f) * 1.5707964f;
        vars->ends[0] = swung(target, aim, swing);
        rise = (1.0f - math_cos(swing)) * 2.0f;
        vars->ends[0] = vu0_add_z(vars->ends[0], vu0_float_x(rise));
        vars->ends[0] = vector_lerp(left, vars->ends[0], control_boss_beam_aim_blend[0] * control_boss_beam_aim_blend[0]);
        hit = find_hit(&middle, &vars->ends[0], 0, moby, &damage);
        if (hit) {
            Moby *other;

            set_vec(&vars->ends[0], &collision_hit.position);
            set_vec(&vars->normal, &collision_hit.normal);
            other = collision_hit.moby;
            if (other != 0) {
                if (state_of(other) != 0xFE && state_of(other) != 0xFD && other->class_id == 0x10A9) {
                    moby_set_state(other, 5, -1);
                } else {
                    other = collision_hit.moby;
                    if (other != 0 && other->state != 0xFE && other->state != 0xFD && other->class_id != 0x10A9) {
                        vu0_q away;
                        vu0_q step = vu0_resize_copy(vu0_sub_xyz(vars->ends[0], middle), other->radius * 0.00048828125f);

                        vars->ends[0] = vu0_add_xyz(vars->ends[0], step);
                        away = vu0_sub_xyz(center_of(collision_hit.moby), middle);
                        vu0_normalize(&away);
                        vars->normal = away;
                    }
                }
            }
        }
        swing = (math_sin(angle_add(angle, 0.7853982f)) * 0.5f + 0.5f) * 1.5707964f;
        vars->ends[1] = swung(target, aim, swing);
        rise = (1.0f - math_cos(swing)) * 2.0f;
        vars->ends[1] = vu0_add_z(vars->ends[1], vu0_float_x(rise));
        vars->ends[1] = vector_lerp(right, vars->ends[1], control_boss_beam_aim_blend[0] * control_boss_beam_aim_blend[0]);
        hit = find_hit(&middle, &vars->ends[1], 0, moby, &damage);
        if (hit) {
            Moby *other;

            set_vec(&vars->ends[1], &collision_hit.position);
            set_vec(&vars->normal, &collision_hit.normal);
            other = collision_hit.moby;
            if (other != 0 && other->state != 0xFE && other->state != 0xFD && other->class_id != 0x10A9) {
                vu0_q away;
                vu0_q step = vu0_resize_copy(vu0_sub_xyz(vars->ends[1], middle), other->radius * 0.00048828125f);

                vars->ends[1] = vu0_add_xyz(vars->ends[1], step);
                away = vu0_sub_xyz(center_of(collision_hit.moby), middle);
                vu0_normalize(&away);
                vars->normal = away;
            }
        }
    }
    size = 0;
    {
        BeamCalls *calls = beam_gun_arcs_get_interface(0x2018, 0, &size);
        Pairs pairs = pairs_of(&left, &right, vars->ends);

        if (moby->kind == 3) {
            s32 i;

            for (i = 0; i < 6; i++) {
                Moby **beam = beam_at(vars, i);
                Pair *pair = pair_at(&pairs, i);

                if (*beam == 0 || class_of(*beam) != 0x2018 || state_of(*beam) == 0xFE || state_of(*beam) == 0xFD) {
                    *beam = ribbon_moby_request_spawn(D_002224A0, pair->start, pair->end, rand_int(10, 20), 4, 1, control_boss_arc_style, 0, 0, 0xFFF1B0FF);
                } else {
                    set_start(calls, *beam, pair->start);
                    set_end(calls, *beam, pair->end);
                }
            }
        } else {
            s32 i;

            for (i = 0; i < 2; i++) {
                Moby **beam = beam_at(vars, i);
                Pair *pair = pair_at(&pairs, i);

                if (*beam == 0 || class_of(*beam) != 0x2018 || state_of(*beam) == 0xFE || state_of(*beam) == 0xFD) {
                    *beam = ribbon_moby_request_spawn(D_002224A0, pair->start, pair->end, rand_int(10, 20), 4, 1, control_boss_arc_style, 0, 0, 0xFFFF7F7F);
                } else {
                    set_start(calls, *beam, pair->start);
                    set_end(calls, *beam, pair->end);
                }
            }
        }
    }
    {
        vu0_q low = vu0_pair_const_q(0, 0);
        vu0_q high = vu0_pair_const_q(0x3D4CCCCE, 0);
        vu0_q rise = vu0_join(low, high);

        effect_spawn_spark_burst(D_002224A0, right, rise, 2, 0.1f, 0.13333334f, 0.0f, 1, 30, 0x7F7F2000, 0);
        effect_spawn_spark_burst(D_002224A0, left, rise, 2, 0.1f, 0.13333334f, 0.0f, 1, 30, 0x7F7F2000, 0);
        effect_spawn_spark_burst(D_002224A0, vars->ends[0], rise, 2, 0.1f, 0.13333334f, 0.0f, 1, 30, 0x7F7F2000, 0);
        effect_spawn_spark_burst(D_002224A0, vars->ends[1], rise, 2, 0.1f, 0.13333334f, 0.0f, 1, 30, 0x7F7F2000, 0);
    }
    callback_list_append(draw_callbacks, beam_gun_glow_draw, moby);
}
