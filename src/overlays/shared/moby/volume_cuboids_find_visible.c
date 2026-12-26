/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x4E];
    u8 inside;
    u8 pad4F[5];
    s32 group;
    u8 pad58[0xC];
    f32 depth;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x12];
    s16 count;
    u8 pad14[0xC];
    s32 *cuboids;
    u8 pad24[0xC];
} Group;

typedef struct {
    u8 pad0[0x20];
    Group groups[1];
} GroupTable;

typedef struct {
    vu0_q axes[3];
    vu0_q position;
    u8 pad40[0x3C];
    f32 radius;
} Cuboid;

typedef struct {
    s32 count;
} Counter;

typedef struct {
    u8 on;
} Flag;

extern GroupTable *level_areas[2];
extern s32 draw_camera[2];
extern Cuboid *level_cuboids;
extern vu0_q camera_position;
extern s32 weather_opening_indices[];
extern f32 weather_opening_distances[];
extern u8 weather_opening_sides[];

Moby *weather_controller_moby = NULL;
Counter weather_visible_opening_count = { 0 };
u8 weather_openings_front_visible = 0;
u8 weather_openings_back_visible = 0;
u8 D_00220B7E = 0;
s32 weather_opening_camera_index = 0xffffffff;

extern s32 effect_sphere_is_visible(void *, vu0_q *, f32, f32);
extern s32 cuboid_contains_point(vu0_q *, s32, f32 *);
extern void weather_openings_sort_by_distance(s32, s32);
extern s32 weather_opening_is_blocked(s32);

#define DOT(a, b, acc, saved) (saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc), vu0_read_x(saved[0]))

/* The two points' squared distance. */
static __inline__ f32 distance2(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[1];
    vu0_q v = vu0_sub_xyz(*a, *b);
    s32 acc;

    return DOT(v, v, acc, saved);
}

static __inline__ u8 in_view(Cuboid *cuboid) {
    if (effect_sphere_is_visible(draw_camera, &cuboid->position, 255.0f, cuboid->radius) == -1) {
        return 0;
    }
    return 1;
}

/* Whether a point lies further along a cuboid's first axis than its centre. */
static __inline__ u8 before(const vu0_q *point, const Cuboid *cuboid) {
    vu0_q saved[1];
    s32 acc;
    f32 at = DOT(*point, cuboid->axes[0], acc, saved);
    Flag r;

    r.on = DOT(cuboid->position, cuboid->axes[0], acc, saved) < at;
    return r.on;
}

static __inline__ u8 faces(Cuboid *cuboid) {
    if (before(&camera_position, cuboid)) {
        return 1;
    }
    return 0;
}

/* Finds the cuboids of a group that the camera is in or sees, notes for each its distance and the side the camera is on,
 * and sorts them by distance. */
void volume_cuboids_find_visible(void) {
    Vars *vars = weather_controller_moby->vars;
    Group *group;
    s32 i;
    s32 j;

    weather_visible_opening_count.count = 0;
    weather_openings_front_visible = 0;
    weather_openings_back_visible = 0;
    D_00220B7E = 0;
    weather_opening_camera_index = -1;
    if (vars->group == -1) {
        if (vars->inside) {
            vars->depth = 1.0f;
        } else {
            vars->depth = 0.0f;
        }
        return;
    }
    group = &level_areas[0]->groups[vars->group];
    if (vars->inside) {
        vars->depth = 1.0f;
    }
    for (i = 0; i < group->count; i++) {
        vu0_q hit;

        if (cuboid_contains_point(&camera_position, group->cuboids[i], (f32 *)&hit) != 0) {
            weather_opening_camera_index = i;
            if (vu0_lane_x(hit) < 0.0f) {
                vars->depth = 0.0f;
                vars->inside = 0;
            } else {
                vars->inside = 1;
                vars->depth = vu0_lane_x(hit);
            }
        }
        if (weather_visible_opening_count.count != 64) {
            Cuboid *cuboid = &level_cuboids[group->cuboids[i]];

            if (in_view(cuboid)) {
                weather_opening_indices[weather_visible_opening_count.count] = i;
                weather_opening_distances[weather_visible_opening_count.count] = distance2(&cuboid->position, &camera_position);
                if (faces(cuboid)) {
                    weather_openings_front_visible = 1;
                    weather_opening_sides[weather_visible_opening_count.count] = 1;
                } else {
                    weather_openings_back_visible = 1;
                    weather_opening_sides[weather_visible_opening_count.count] = 0;
                }
                weather_visible_opening_count.count++;
            }
        }
    }
    for (j = 0; j < weather_visible_opening_count.count; j++) {
        if (weather_opening_sides[j] == 0 && weather_opening_distances[j] < 4096.0f && (vars->inside || weather_opening_is_blocked(j) != 0)) {
            D_00220B7E = 1;
        }
    }
    if (weather_visible_opening_count.count != 0) {
        weather_openings_sort_by_distance(0, weather_visible_opening_count.count);
    }
}
