/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x20];
    vu0_q axes[4];
    u8 pad60[0x40];
    vu0_q position;
    u8 padB0[0x130 - 0xB0];
    vu0_q velocity;
    u8 pad140[0x210 - 0x140];
    s32 f210;
    u8 pad214[0x1848 - 0x214];
    s32 gun_target;
    u8 pad184C[0x25C4 - 0x184C];
    f32 time_scale;
    u8 pad25C8[0xC];
    s32 state_type;
    u8 pad25D8[0x266D - 0x25D8];
    u8 is_local;
    u8 pad266E[0x2EF0 - 0x266E];
    void *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 index;
    u8 pad2F14[0x2F5C - 0x2F14];
    s32 camera_visibility;
} Hero;

typedef struct {
    u8 pad00[0x18];
    s32 f18;
    s32 f1C;
    u8 pad20[0x20];
    vu0_q normal;
} CollisionHit;

extern f32 seconds_per_frame;
extern u8 hero_steep_check_throttle_enabled[1];
extern CollisionHit coll_hit;
extern vu0_q coll_hit_normal; /* the normal in `coll_hit` */
extern s32 game_frame_count;
extern f32 hero_get_ground_speed(Hero *, vu0_q *);
extern void hero_set_point_height(Hero *, vu0_q *, vu0_q *, f32);
extern f32 hero_get_slope_angle(Hero *, vu0_q *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 collision_hit_material(void);

/* The length of a vector on the ground plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* A point turned by a matrix. */
static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* The point a height above the hero's feet. */
static __inline__ void point_above(Hero *hero, vu0_q *point, f32 height) {
    *point = vu0_join(vu0_pair_const_q(0, 0), vu0_z_and_zero(height));
    *point = turned(*point, hero->axes);
    *point = vu0_add_xyz(*point, hero->position);
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Sets a vector to another one scaled to length 1; a zero vector stays zero. */
static __inline__ void set_unit(vu0_q *unit, const vu0_q *v) {
    vu0_q r = *v;

    vu0_normalize(&r);
    *unit = r;
}

/* Takes the part of a speed that goes into a surface out of it. */
static __inline__ void stop_into(vu0_q *speed, vu0_q *normal) {
    f32 into = dot(*normal, *speed);

    if (into < 0.0f) {
        *normal = vu0_scale_xyz(*normal, vu0_float_x(-into));
        *speed = vu0_add_xyz(*speed, *normal);
    }
}

/* Casts two lines ahead of the moving hero. A slope of 50 degrees and more, or ground of kind 8 or 12, is remembered
   and the speed into it is taken out. along_front makes the lines follow the hero's front, not the speed. */
void hero_block_steep_ground(Hero *hero, s32 along_front) {
    vu0_q front;
    vu0_q low_start;
    vu0_q low_end;
    vu0_q start;
    f32 reach, height, slope;
    s32 material;

    if (hero_get_ground_speed(hero, &hero->velocity) < seconds_per_frame * 0.1f * hero->time_scale) {
        return;
    }
    if (hero->is_local == 0 && hero_steep_check_throttle_enabled[0] != 0 && (hero->index & 7) != (game_frame_count & 7) && hero->camera_visibility < 0 && hero->gun_target == 0) {
        return;
    }
    height = 0.37f;
    reach = 0.5f;
    if (hero->state_type == 0x11 || hero->state_type == 0x12) {
        height = 0.0f;
        reach = 0.7f;
    }
    point_above(hero, &start, height);
    point_above(hero, &low_start, height * 0.3f);
    if (along_front != 0 || length_xy(hero->velocity) < 0.01f) {
        front = vu0_resize_copy(hero->axes[0], reach);
        low_end = vu0_resize_copy(hero->axes[0], reach * 1.4f);
    } else {
        hero_set_point_height(hero, &front, &hero->velocity, 0.0f);
        front = vu0_resize_copy(front, reach);
        low_end = vu0_scale_xyz(front, vu0_const_x(0x3FB33333));
    }
    front = vu0_add_xyz(front, start);
    low_end = vu0_add_xyz(low_end, low_start);
    material = -1;
    if (coll_test_line(&low_start, &low_end, 2, hero->moby, 0) != 0 && coll_hit.f1C > 0) {
        material = collision_hit_material();
    }
    slope = 0.0f;
    if (coll_test_line(&start, &front, 2, hero->moby, 0) != 0 && coll_hit.f1C > 0) {
        slope = hero_get_slope_angle(hero, &coll_hit.normal);
    }
    if (slope >= 0.87266463f || material == 8 || material == 12) {
        CollisionHit *hit = &coll_hit;

        hero->f210 = hit->f18;
        hero_set_point_height(hero, &hit->normal, &hit->normal, 0.0f);
        set_unit(&hit->normal, &hit->normal);
        stop_into(&hero->velocity, &coll_hit_normal);
    }
}
