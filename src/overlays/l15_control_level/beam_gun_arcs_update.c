/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xBC - 0x21];
    s16 class_id;
} Beam;

typedef struct {
    u8 pad0[0x108];
    void *body;
    u8 pad10C[0x1B4 - 0x10C];
    f32 power;
    u8 pad1B8[0x368 - 0x1B8];
    Beam *beams[6];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x69 - 0x20];
    u8 kind;
    u8 pad6A[0xAC - 0x6A];
    Vars *vars;
} Moby;

typedef struct {
    vu0_q q;
} Vector;

/* One entry of the lights: four numbers, then a place with its size in w. */
typedef struct {
    vu0_q shape;
    vu0_q place;
} Light;

/* The calls that move a beam. */
typedef struct {
    u8 pad0[8];
    void (*set_end)(Beam *, vu0_q *);
    void (*set_start)(Beam *, vu0_q *);
} BeamCalls;

s32 beam_gun_frame = 0;
s32 control_boss_light = 0;

extern s32 D_002224A0[2];
extern Light dynamic_lights[];
extern vu0_q beam_gun_first_arc_ends[2];
extern vu0_q beam_gun_second_arc_ends[2];
extern f32 arc_angles[];
extern f32 arc_fractions[];
extern s32 arc_sides[];
extern u8 control_boss_arc_style[];

extern s32 random_next_int(void);
extern Beam *ribbon_moby_request_spawn(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, s32, s32);
extern void moby_joint_world_position(void *, s32, vu0_q *);
extern s32 rand_int(s32, s32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern BeamCalls *beam_gun_arcs_get_interface(s32, s32, s32 *);
extern void beam_draw_layered(Moby *, f32, s32, vu0_q, vu0_q);
extern void beam_puff_spawn(Moby *, s32, f32);

/* Four numbers as a vector. */
static __inline__ vu0_q vector_of(f32 x, f32 y, f32 z, f32 w) {
    return vu0_join(vu0_pair_floats(x, y), vu0_pair_floats(z, w));
}

/* A random number from 0 to 1. */
static __inline__ f32 random_part(void) {
    return (f32)(random_next_int() % 0x8000) / 32768.0f;
}

/* The cross product of the lines from a point to two others, at a length. */
static __inline__ vu0_q across(vu0_q at, vu0_q line, f32 length) {
    vu0_q saved[2];

    return vu0_resize_copy_in(vu0_cross_xyz(at, line, at), length, saved);
}

/* Stores a vector at a length of 1. */
static __inline__ void unit_at(vu0_q *to, vu0_q v) {
    *to = v;
    vu0_normalize(to);
}

/* The quaternion of a turn about a unit axis; half is half the angle. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 half) {
    s32 vf15;
    vu0_q lanes, clear, quat;

    lanes = vu0_c60_apart(half, vf15);
    __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(clear));
    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(quat) : "j"(axis), "j"(lanes));
    __asm__("vsuby.w %0, %1, %2y" : "+j"(quat) : "j"(clear), "j"(lanes));
    return quat;
}

/* v turned about a unit axis. */
static __inline__ vu0_q turned(vu0_q v, vu0_q axis, f32 angle) {
    return vu0_spin_back(v, vu0_scale_root2(axis_quat(axis, angle * 0.5f)));
}

/* Keeps the six beams between the two arms of the object alive: draws the strips, sets the light and makes a new beam or
 * moves the old one to a random point of its strip. */
void beam_gun_arcs_update(Moby *moby) {
    Vars *pvars = moby->vars;
    vu0_q a, b, c, d;
    s32 call_data;
    BeamCalls *calls;
    s32 i;

    if (moby->kind == 3) {
        moby_joint_world_position(pvars->body, 8, &a);
        moby_joint_world_position(pvars->body, 9, &b);
        moby_joint_world_position(pvars->body, 8, &c);
        moby_joint_world_position(pvars->body, 9, &d);
        vector_lerp(a, c, pvars->power);
        vector_lerp(b, d, pvars->power);
        beam_puff_spawn(moby, 0, pvars->power);
        beam_puff_spawn(moby, 1, pvars->power);
        beam_draw_layered(moby, pvars->power, beam_gun_frame, beam_gun_second_arc_ends[0], beam_gun_second_arc_ends[1]);
        beam_draw_layered(moby, pvars->power, beam_gun_frame, beam_gun_first_arc_ends[0], beam_gun_first_arc_ends[1]);
        if (beam_gun_frame % 5 == 0) {
            beam_puff_spawn(moby, 2, pvars->power);
            beam_puff_spawn(moby, 3, pvars->power);
        }
    } else {
        moby_joint_world_position(moby, 0, &a);
        moby_joint_world_position(moby, 1, &b);
        moby_joint_world_position(moby, 2, &c);
        moby_joint_world_position(moby, 3, &d);
        vector_lerp(a, c, pvars->power);
        vector_lerp(b, d, pvars->power);
        beam_draw_layered(moby, pvars->power, beam_gun_frame, a, c);
        beam_draw_layered(moby, pvars->power, beam_gun_frame, b, d);
        beam_puff_spawn(moby, 0, pvars->power);
        beam_puff_spawn(moby, 1, pvars->power);
    }
    call_data = 0;
    calls = beam_gun_arcs_get_interface(0x2018, 0, &call_data);
    if (control_boss_light != 0) {
        Light *light = &dynamic_lights[control_boss_light];

        if (moby->kind == 3) {
            light->shape = vector_of(pvars->power, pvars->power * 0.1f, pvars->power * 0.75f, pvars->power * 2.0f);
            light->place = moby->position;
            light->place = vu0_set_w(light->place, vu0_w_float(pvars->power * 10.0f + 0.0001f));
        } else {
            light->shape = vector_of(pvars->power * 0.1f, pvars->power * 0.1f, pvars->power, pvars->power * 0.4f);
            light->place = moby->position;
            light->place = vu0_set_w(light->place, vu0_w_float(pvars->power * 10.0f + 0.0001f));
        }
    }
    for (i = 0; i < 6; i++) {
        Beam *beam = pvars->beams[i];
        vu0_q from, to;

        if (beam == 0 || beam->class_id != 0x2018 || beam->state == 0xFE || beam->state == 0xFD) {
            Vector point;
            vu0_q side;

            arc_angles[i] = random_part() * 2.0f * 3.14159265f;
            arc_fractions[i] = random_part();
            arc_sides[i] = beam_gun_frame & 1;
            if (moby->kind == 3) {
                if (arc_sides[i]) {
                    side = b;
                    from = beam_gun_first_arc_ends[0];
                    to = beam_gun_first_arc_ends[1];
                } else {
                    side = a;
                    from = beam_gun_second_arc_ends[0];
                    to = beam_gun_second_arc_ends[1];
                }
                point.q = vector_lerp(from, to, arc_fractions[0]);
                pvars->beams[i] = ribbon_moby_request_spawn(D_002224A0, &point.q, &side, 2, 4, 1, control_boss_arc_style, 0, 0, ((s32)(pvars->power * 255.0f) << 24) | 0x3FFF1FFF);
            } else {
                vu0_q axis, way, line, at;
                s32 kind = rand_int(2, 3);

                if (arc_sides[i]) {
                    from = b;
                    to = d;
                } else {
                    from = a;
                    to = c;
                }
                way = vu0_sub_xyz(moby->position, from);
                line = vu0_sub_xyz(to, from);
                side = across(way, line, pvars->power * 5.0f);
                unit_at(&axis, line);
                side = turned(side, axis, arc_angles[i]);
                at = vector_lerp(from, to, arc_fractions[i]);
                side = vu0_add_xyz(side, at);
                point.q = at;
                pvars->beams[i] = ribbon_moby_request_spawn(D_002224A0, &point.q, &side, kind, 4, 1, control_boss_arc_style, 0, 0, ((s32)(pvars->power * 255.0f) << 24) | 0xFF4F4F);
            }
        } else {
            Vector point;
            vu0_q side, start;

            if (moby->kind == 3) {
                if (random_next_int() & 1) {
                    start = a;
                    from = beam_gun_second_arc_ends[0];
                    to = beam_gun_second_arc_ends[1];
                } else {
                    from = beam_gun_first_arc_ends[0];
                    start = b;
                    to = beam_gun_first_arc_ends[1];
                }
                side = start;
                point.q = vector_lerp(from, to, arc_fractions[i]);
            } else {
                vu0_q axis, way, line, at;

                if (random_next_int() & 1) {
                    from = b;
                    to = d;
                } else {
                    from = a;
                    to = c;
                }
                way = vu0_sub_xyz(moby->position, from);
                line = vu0_sub_xyz(to, from);
                side = across(way, line, pvars->power * 5.0f);
                unit_at(&axis, line);
                side = turned(side, axis, arc_angles[i]);
                at = vector_lerp(from, to, arc_fractions[i]);
                side = vu0_add_xyz(side, at);
                point.q = at;
            }
            calls->set_start(pvars->beams[i], &side);
            calls->set_end(pvars->beams[i], &point.q);
        }
    }
    beam_gun_frame++;
}
