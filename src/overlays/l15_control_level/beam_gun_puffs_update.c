/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

struct Moby;

typedef struct {
    u8 pad00[0x108];
    struct Moby *body;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x69 - 0x20];
    u8 kind;
    u8 pad6A[0xAC - 0x6A];
    Vars *vars;
} Moby;

typedef struct {
    f32 along;
    f32 angle;
    f32 angle_rate;
    f32 angle_accel;
    f32 age;
    f32 speed;
    f32 accel;
    f32 scroll;
    f32 scroll_speed;
    s32 color_low;
    s32 color_high;
    s32 joint_index;
    f32 spin;
    f32 sprite_angle;
    f32 jitter;
    s32 type;
    vu0_q position;
} BeamPuff;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern s32 spark_pool_is_used(s32);
extern void spark_pool_free(s32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern s32 color_mix(s32, s32, f32);
extern f32 angle_add(f32, f32);
extern void beam_gun_flipbook_draw(s32, vu0_q, vu0_q, f32, f32, f32, f32, f32);
extern struct {
    vu0_q *points;
    s32 *colors;
} quad_corners;

s32 D_00222140 = 0;
f32 control_boss_beam_aim_blend = 0;
extern vu0_q beam_gun_first_arc_ends[2];
extern vu0_q beam_gun_second_arc_ends[2];
extern BeamPuff spark_pool[256];

static __inline__ void put(vu0_q *out, vu0_q v) {
    vu0_q slot[1];

    slot[0] = vu0_copy(v);
    *out = slot[0];
}

static __inline__ void set_vec(vu0_q *to, vu0_q v) {
    *to = v;
}

static __inline__ vu0_q get_vec(const vu0_q *v) {
    return *v;
}

/* A vector resized to a length, read through its address. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    return vu0_resize_copy(get_vec(&v), length);
}

static __inline__ void add_to(vu0_q *to, vu0_q step) {
    *to = vu0_add_xyz(*to, step);
}

static __inline__ void set_colors(s32 color) {
    quad_corners.colors[0] = color;
    quad_corners.colors[1] = color;
    quad_corners.colors[2] = color;
    quad_corners.colors[3] = color;
}

/* v turned around an axis. */
static __inline__ vu0_q spun(vu0_q v, vu0_q axis, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);
    vu0_q quat = vu0_axis_xyz(axis, lanes);

    quat = vu0_sub_y_w(quat, vu0_clear_here(), lanes);
    return vu0_spin_back(v, vu0_scale_root2(quat));
}

/* FAKEMATCH: the disc saves $fp, which holds the word of the root of 2, with sq. The word is a 32-bit variable (daddu copies, its place in the
 * register order), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void beam_gun_puffs_update(Moby *moby) __attribute__((register_precision(fp, 128)));

/* Draws the puffs that run along a beam between two joints of the moby, and moves each of them on.
 * tail is never set, as on the disc: `beam_gun_flipbook_draw` gets it from a register that nothing has written. */
void beam_gun_puffs_update(Moby *moby) {
    vu0_q from, to, axis;
    vu0_q along;
    vu0_q offset, side_vector, to_moby, side_axis, center, point, place, tail;
    Vars *pvars;
    BeamPuff *puff;
    s32 i;
    f32 clamped_age, size, gone;
    s32 high;

    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    gs_set_texture(&quad_corners, 0x63);
    pvars = moby->vars;
    for (i = 0; i < 256; i++) {
        if (spark_pool_is_used(i)) {
            puff = &spark_pool[i];
            if (puff->type == 0) {
                if (D_00222140 == 0) {
                    clamped_age = puff->age;
                    if (clamped_age > 1.0f) clamped_age = 1.0f;
                    if (puff->joint_index == 3) {
                        moby_joint_world_position(pvars->body, 9, &from);
                        moby_joint_world_position(pvars->body, 9, &to);
                    } else if (puff->joint_index == 2) {
                        moby_joint_world_position(pvars->body, 8, &from);
                        moby_joint_world_position(pvars->body, 8, &to);
                    } else if (puff->joint_index == 1) {
                        if (moby->kind == 3) {
                            from = beam_gun_second_arc_ends[0];
                            to = beam_gun_second_arc_ends[1];
                        } else {
                            moby_joint_world_position(moby, 1, &from);
                            moby_joint_world_position(moby, 3, &to);
                        }
                    } else {
                        if (moby->kind == 3) {
                            from = beam_gun_first_arc_ends[0];
                            to = beam_gun_first_arc_ends[1];
                        } else {
                            moby_joint_world_position(moby, 0, &from);
                            moby_joint_world_position(moby, 2, &to);
                        }
                    }
                    to_moby = vu0_sub_xyz(moby->position, from);
                    along = vu0_sub_xyz(to, from);
                    side_axis = vu0_cross_xyz(to_moby, along, to_moby);
                    side_vector = side_axis;
                    /* FAKEMATCH: leaves no code. The disc keeps the cross product and its copy in two registers, one for each arm; without a
                     * second set of side, gcse's copy propagation reads side in both arms and drops the copy. */
                    side_axis = get_vec(&side_axis);
                    if (moby->kind == 1) {
                        offset = vu0_resize_own_line(side_vector, (1.0f - clamped_age) * 2.0f * (1.0f - puff->jitter));
                    } else {
                        offset = resized(side_axis, (1.0f - clamped_age) * 4.0f * (1.0f - puff->jitter));
                    }
                    set_vec(&axis, along);
                    vu0_normalize(&axis);
                    offset = spun(offset, axis, puff->angle);
                    place = vector_lerp(from, to, puff->along);
                    center = place;
                    add_to(&place, offset);
                    point = place;
                    if (moby->kind == 1) {
                        size = clamped_age * 0.65f + puff->jitter * 0.5f + 0.3f;
                    } else {
                        size = (clamped_age * 0.65f + puff->jitter * 0.5f + 0.3f) * 1.15f;
                    }
                    if (puff->age > 1.0f) {
                        clamped_age = puff->age - 1.0f;
                        set_colors(color_mix(puff->color_high, puff->color_high & 0xFFFFFF, clamped_age * clamped_age));
                    } else {
                        high = color_mix(puff->color_low, puff->color_high, clamped_age) & 0xFF000000;
                        gone = 1.0f - clamped_age;
                        set_colors((color_mix(puff->color_low, puff->color_high, 1.0f - gone * gone) & 0xFFFFFF) | high);
                    }
                    if (moby->kind == 1) {
                        place = vector_lerp(point, to, control_boss_beam_aim_blend * control_boss_beam_aim_blend);
                    } else {
                        place = vector_lerp(point, center, control_boss_beam_aim_blend * control_boss_beam_aim_blend);
                    }
                    if (moby->kind == 3) {
                        beam_gun_flipbook_draw(1, place, tail, puff->scroll, puff->sprite_angle, size, size, 0.25f);
                    } else {
                        beam_gun_flipbook_draw(1, place, tail, puff->scroll, puff->sprite_angle, size, size, 0.0f);
                    }
                    put(&puff->position, place);
                    puff->scroll += puff->scroll_speed;
                    if (puff->scroll > 1.0f) puff->scroll -= 1.0f;
                    puff->angle = angle_add(puff->angle, puff->angle_rate);
                    puff->angle_rate += puff->angle_accel;
                    puff->sprite_angle = angle_add(puff->sprite_angle, puff->spin);
                    puff->age += puff->speed;
                    puff->speed += puff->accel;
                    if (puff->age >= 2.0f) spark_pool_free(i);
                } else {
                    spark_pool_free(i);
                }
            }
        }
    }
}
