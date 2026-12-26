/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*get_view_index)(Hero *);
} HeroMethods;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0x266D - 0x18];
    u8 is_local;
    u8 pad266E[0x2EFC - 0x266E];
    vu0_q *view_camera;
};

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xB2 - 0x20];
    s16 fB2;
    u8 padB4[0xE0 - 0xB4];
    vu0_q up_direction;
} Moby;

typedef struct {
    u8 pad0[0x378];
    Moby *locked_targets[6];
} Vars;

typedef struct {
    u8 pad0[0x14];
    f32 height;
} Health;

extern vu0_q walker_lock_mark_offset;
vu0_q *walker_lock_mark_offset_ptr = &walker_lock_mark_offset;
extern s32 game_frame_count;
extern vu0_q collision_hit_point[];
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern f32 lerp_float_pal(f32, f32, f32);
extern Health *moby_get_damage_vars_pal(Moby *);
extern void ridden_vehicle_set_collision(Moby *, s32);
extern vu0_q walker_get_gun_origin(void *);
extern vu0_q walker_get_other_gun_origin(void *);
extern s32 walker_target_count(Moby *, Vars *);
extern void target_marker_add(s32, Moby *, s32, f32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    b = vu0_sub_xyz(a, b);
    saved[1] = vu0_sqrt_slot_x(vu0_sum_lo_xyz(vu0_square(b), vu0_ones()), saved);
    return vu0_read_x(saved[1]);
}

/* The vector at an address. */
static __inline__ vu0_q by_address(const vu0_q *v) {
    return *v;
}

/* Draws the mark of a gun at a point when the hero's marks are on. */
static __inline__ void mark(Hero *hero, Moby *moby, s32 color, f32 fade, vu0_q *at, f32 spin) {
    if (hero->is_local != 0) {
        target_marker_add(hero->methods->get_view_index(hero), moby, color, fade, at, 0x27, -1, 4, spin, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
}

/* Marks the targets a gun has locked on and, when it is not the first pass, the point its line of fire hits. */
vu0_q walker_mark_locked_targets(Moby *moby, Vars *vars, Hero *hero, vu0_q aim, f32 *reach, s32 first) {
    vu0_q at;
    vu0_q from;
    s32 count;
    s32 color;
    s32 i;
    f32 far;
    f32 spin;
    f32 level;
    vu0_q *start;

    if (first != 0) {
        from = walker_get_gun_origin(moby);
    } else {
        from = walker_get_other_gun_origin(moby);
    }
    at = moby->position;
    count = walker_target_count(moby, vars);
    color = count == 6 ? 0x8000FFFF : 0x801020FF;
    for (i = 0; i < 6; i++) {
        Moby *target = vars->locked_targets[i];

        if (target != 0) {
            f32 fade;
            Health *health = moby_get_damage_vars_pal(target);
            f32 height = 0.1f;

            if (health != 0) {
                height = health->height;
            }
            at = vu0_add_xyz(vu0_add_xyz(*walker_lock_mark_offset_ptr, target->position), vu0_scale_xyz(target->up_direction, vu0_float_x(height)));
            spin = distance(from, at) / 40.0f;
            *reach = spin;
            level = distance(*hero->view_camera, at) / 150.0f;
            spin = (game_frame_count + moby->fB2) % 200 / 200.0f;
            spin = (spin - 0.5f) * 3.14159274f * 2.0f;
            fade = fabs_asm(1.0f - level * 0.6f);
            mark(hero, moby, color, fade, &at, spin);
        }
    }
    if (first == 0) {
        vu0_q sight = by_address(&aim);
        vu0_q way = vu0_scale_xyz(sight, vu0_const_x(0x42200000));

        color = count == 6 ? 0xFF0FFFFF : 0xFF0FFF0F;
        at = vu0_add_xyz(from, way);
        start = &from;
        ridden_vehicle_set_collision(moby, 0);
        far = coll_test_line(start, &at, 0, moby, 0) != 0 ? distance(from, collision_hit_point[0]) / 40.0f : 1.0f;
        ridden_vehicle_set_collision(moby, 1);
        if (far < *reach) {
            *reach = lerp_float_pal(*reach, far, 0.23861672f);
        } else {
            *reach = lerp_float_pal(*reach, far, 0.034792762f);
        }
        at = vu0_add_xyz(vu0_add_xyz(*walker_lock_mark_offset_ptr, from), vu0_scale_xyz(way, vu0_load_x(*reach)));
        level = distance(*hero->view_camera, at) / 150.0f;
        far = fabs_asm(0.9f - level * 0.65f);
        mark(hero, moby, color, far, &at, 0.0f);
    }
    return at;
}
