/* cflags: @divpad -fno-rerun-loop-opt -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x108];
    void *body;
    u8 pad10C[0x2B0 - 0x10C];
    vu0_q ends[2];
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x69 - 0x20];
    u8 kind;
    u8 pad6A[0xAC - 0x6A];
    Vars *vars;
} Moby;

typedef struct {
    s32 f0;
    f32 angle;
    f32 rate;
    f32 rate_accel;
    f32 age;
    f32 speed;
    f32 accel;
    f32 scroll;
    f32 scroll_speed;
    s32 low;
    s32 high;
    s32 side_index;
    f32 spin;
    f32 sprite_angle;
    f32 jitter;
    s32 type;
    vu0_q position;
} Spark;

typedef struct {
    vu0_q *corners;
    s32 *colors;
} Sprite;

extern Sprite quad_corners;
s32 D_00222140 = 0;
extern Spark spark_pool_l15[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern s32 spark_pool_is_used(s32);
extern void spark_pool_free(s32);
extern void moby_joint_world_position(void *, s32, vu0_q *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern s32 color_mix(s32, s32, f32);
extern f32 angle_add(f32, f32);
extern void beam_gun_flipbook_draw(s32, vu0_q, vu0_q, f32, f32, f32, f32, f32);

/* Stores the place in the spark through a copy of its own. */
static __inline__ void put(vu0_q *out, vu0_q v) {
    vu0_q slot[1];

    slot[0] = vu0_copy(v);
    *out = slot[0];
}

static __inline__ void set_vec(vu0_q *to, vu0_q v) {
    *to = v;
}

/* The place a part of the way between two points. The offset beside the way is turned around it by an angle, but nobody adds it. */
static __inline__ vu0_q place_at(vu0_q from, vu0_q to, const f32 *at, vu0_q offset, vu0_q axis, const f32 *angle) {
    f32 part = *at;
    f32 half = 0.5f;
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(*angle * half, vf15);
    vu0_q quat = vu0_axis_xyz(axis, lanes);

    quat = vu0_sub_y_w(quat, vu0_clear_here(), lanes);
    vu0_spin_back_dead(offset, vu0_scale_root2(quat));
    return vector_lerp(from, to, part);
}

static __inline__ void set_colors(s32 color) {
    quad_corners.colors[0] = color;
    quad_corners.colors[1] = color;
    quad_corners.colors[2] = color;
    quad_corners.colors[3] = color;
}

/* FAKEMATCH: the disc saves $s5, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void beam_gun_sparks_update(Moby *moby) __attribute__((register_precision(s5, 128)));

/* Moves the sparks that fly from a moby's muzzle to its target and draws each as a sprite.
 * tail is never set, as on the disc: `beam_gun_flipbook_draw` gets it from a register ($s7) that nothing has written. */
void beam_gun_sparks_update(Moby *moby) {
    Vars *pvars;
    s32 i;

    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    gs_set_texture(&quad_corners, 0x63);
    pvars = moby->vars;
    for (i = 0; i < 0x100; i++) {
        if (spark_pool_is_used(i)) {
            Spark *spark = &spark_pool_l15[i];

            if (spark->type == 1) {
                if (D_00222140 == 0) {
                    vu0_q from, target, away, way, side, offset, axis, ones, place, tail;
                    f32 clamped_age = spark->age;
                    f32 size;

                    if (clamped_age > 1.0f) {
                        clamped_age = 1.0f;
                    }
                    if (spark->side_index) {
                        if (moby->kind == 3) {
                            moby_joint_world_position(pvars->body, 9, &from);
                        } else {
                            moby_joint_world_position(moby, 3, &from);
                        }
                        target = pvars->ends[1];
                    } else {
                        if (moby->kind == 3) {
                            moby_joint_world_position(pvars->body, 8, &from);
                        } else {
                            moby_joint_world_position(moby, 2, &from);
                        }
                        target = pvars->ends[0];
                    }
                    away = vu0_sub_xyz(moby->position, from);
                    way = vu0_sub_xyz(target, from);
                    side = vu0_cross_xyz(away, way, away);
                    offset = vu0_copy(vu0_resize_copy_ones(side, (1.0f - clamped_age) * 2.0f * (1.0f - spark->jitter), &ones));
                    set_vec(&axis, way);
                    vu0_normalize_sum(&axis, vu0_sum_lo_xyz(vu0_mul(axis, axis), ones));
                    place = place_at(from, target, &clamped_age, offset, axis, &spark->angle);
                    size = clamped_age * 0.3f + 0.3f;
                    if (moby->kind == 3) {
                        size *= 1.5f;
                    }
                    if (spark->age > 1.0f) {
                        clamped_age = spark->age - 1.0f;
                        set_colors(color_mix(spark->high, spark->high & 0xFFFFFF, clamped_age * clamped_age));
                    } else {
                        s32 alpha = color_mix(spark->low, spark->high, clamped_age) >> 24;
                        f32 left = 1.0f - clamped_age;

                        if (alpha < 0x40) {
                            alpha = 0x40;
                        }
                        alpha <<= 24;
                        set_colors((color_mix(spark->low, spark->high, 1.0f - left * left) & 0xFFFFFF) | alpha);
                    }
                    beam_gun_flipbook_draw(1, place, tail, spark->scroll, spark->sprite_angle, size, size, 0.0f);
                    put(&spark->position, place);
                    spark->scroll += spark->scroll_speed;
                    if (spark->scroll > 1.0f) {
                        spark->scroll -= 1.0f;
                    }
                    spark->angle = angle_add(spark->angle, spark->rate);
                    spark->rate += spark->rate_accel;
                    spark->sprite_angle = angle_add(spark->sprite_angle, spark->spin);
                    spark->age += spark->speed;
                    spark->speed += spark->accel;
                    if (spark->age >= 2.0f) {
                        spark_pool_free(i);
                    }
                } else {
                    spark_pool_free(i);
                }
            }
        }
    }
}
