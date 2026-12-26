/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*get_view_index)(Hero *);
} HeroViewMethods;

struct Hero {
    u8 pad0[0x14];
    HeroViewMethods *methods;
    u8 pad18[0x266D - 0x18];
    u8 is_local;
    u8 pad266E[0x2EFC - 0x266E];
    vu0_q *view_camera;
};

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Model;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Model *class_data;
    u8 pad28[0x98 - 0x28];
    s32 collision;
    u8 pad9C[0xB2 - 0x9C];
    s16 fB2;
} Moby;

typedef struct {
    u8 pad0[0x230];
    Moby *targets[12];
} LockOnDrawVars;

extern vu0_q lock_on_mark_offset;
vu0_q *lock_on_mark_offset_ptr = &lock_on_mark_offset;
extern s32 game_frame_count;
extern s32 is_multiplayer;
extern vu0_q coll_hit_point[];
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern f32 angle_add_pal(f32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern void moby_get_aim_point(Moby *, vu0_q *, s32);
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

/* Where a gun looks from while it locks on, and while it aims. `walker_mark_locked_targets` has two functions in their place. */
static __inline__ vu0_q lock_point(Moby *moby) {
    return moby->position;
}

static __inline__ vu0_q aim_point(Moby *moby) {
    return moby->position;
}

/* Draws a gun's mark at a point when the hero's marks are on. */
static __inline__ void mark(Hero *hero, Moby *moby, s32 color, f32 fade, vu0_q *at, s32 kind, f32 spin) {
    if (hero->is_local != 0) {
        target_marker_add(hero->methods->get_view_index(hero), moby, color, fade, at, kind, -1, 4, spin, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
}

/* Draws a mark on each locked target once, turned further the more locks it has, then (unless
   quiet) a mark where the line of fire ends and one on the next target. Returns the aim point,
   or the moby's position when quiet. */
vu0_q lock_on_draw_marks(Moby *moby, LockOnDrawVars *vars, Hero *hero, vu0_q aim, f32 *reach_fraction, Moby *next, s32 locked) {
    Moby *targets[12];
    s32 lock_count[12];
    vu0_q at;
    vu0_q from;
    vu0_q result;
    s32 lock_slots;
    s32 found;
    s32 target_count;
    s32 color;
    s32 i;
    s32 j;
    f32 distance_fraction;
    f32 spin;
    f32 level;

    if (locked != 0) {
        from = lock_point(moby);
    } else {
        from = aim_point(moby);
    }
    at = moby->position;
    lock_slots = is_multiplayer == 1 ? 6 : 12;
    target_count = 0;
    found = 0;
    for (i = 0; i < lock_slots; i++) {
        Moby *target = vars->targets[i];

        if (target != 0) {
            found++;
            for (j = 0; j < target_count; j++) {
                if (targets[j] == target) {
                    lock_count[j] += 1;
                    break;
                }
            }
            if (j == target_count) {
                targets[target_count] = target;
                lock_count[target_count] = 1;
                target_count++;
            }
        }
    }
    color = found == lock_slots ? 0x8000FFFF : 0x801020FF;
    for (i = 0; i < target_count; i++) {
        f32 fade;

        moby_get_aim_point(targets[i], &at, 0);
        at = vu0_add_xyz(at, *lock_on_mark_offset_ptr);
        spin = distance(from, at) / 40.0f;
        level = distance(*hero->view_camera, at) / 150.0f;
        spin = (game_frame_count + moby->fB2) % 200 / 200.0f;
        spin = angle_add_pal((spin - 0.5f) * 3.14159274f * 2.0f, lock_count[i] * 0.4f);
        fade = fabs_asm(0.8f - level * 0.6f) + lock_count[i] * 0.075f;
        mark(hero, moby, color, fade, &at, 0x60, spin);
    }
    if (locked == 0) {
        vu0_q sight = by_address(&aim);
        vu0_q way = vu0_scale_xyz(sight, vu0_const_x(0x42200000));
        f32 fade;

        color = target_count == lock_slots ? 0xFF0FFFFF : 0xFF0FFF0F;
        at = vu0_add_xyz(from, way);
        moby->collision = 0;
        distance_fraction = coll_test_line(&from, &at, 0, moby, 0) != 0 ? distance(from, coll_hit_point[0]) / 40.0f : 1.0f;
        moby->collision = moby->class_data->f10;
        if (distance_fraction < *reach_fraction) {
            *reach_fraction = lerp_float_pal(*reach_fraction, distance_fraction, 0.23861672f);
        } else {
            *reach_fraction = lerp_float_pal(*reach_fraction, distance_fraction, 0.034792762f);
        }
        at = vu0_add_xyz(vu0_add_xyz(*lock_on_mark_offset_ptr, from), vu0_scale_xyz(way, vu0_load_x(*reach_fraction)));
        level = distance(*hero->view_camera, at) / 150.0f;
        fade = fabs_asm(0.9f - level * 0.65f);
        mark(hero, moby, color, fade, &at, 0x23, 0.0f);
        result = at;
    } else {
        result = moby->position;
    }
    if (next != 0 && found != lock_slots) {
        f32 fade;

        moby_get_aim_point(next, &at, 0);
        at = vu0_add_xyz(at, *lock_on_mark_offset_ptr);
        level = distance(*hero->view_camera, at) / 150.0f;
        fade = fabs_asm(0.7f - level * 0.35f);
        mark(hero, moby, 0x801040FF, fade, &at, 0x60, 0.0f);
    }
    return result;
}
