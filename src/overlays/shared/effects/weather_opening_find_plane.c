/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x4E];
    u8 f4E;
    u8 pad4F[5];
    s32 area_index;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *pvars;
} Moby;

typedef struct {
    u8 pad0[0x20];
    s32 *cuboid_indices;
    u8 pad24[0xC];
} Path;

typedef struct {
    u8 pad0[0x20];
    Path paths[1];
} Paths;

typedef struct {
    vu0_q m[4];
    u8 pad40[0x3C];
    f32 f7C;
} Cuboid;

extern vu0_q weather_opening_plane_points_array[];

Moby *weather_controller_moby = 0;
s32 weather_visible_opening_count = 0;
u8 weather_openings_front_visible = 0;
u8 weather_openings_back_visible = 0;
f32 weather_opening_reach_margin = 10.0f;
vu0_q *weather_opening_plane_points = weather_opening_plane_points_array;
extern Paths *level_areas;
extern Cuboid *level_cuboids;
extern s32 weather_opening_indices[];
extern f32 weather_opening_distances[];
extern u8 weather_opening_sides[];

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Finds the box of the current path that a point is far enough into and gives the plane of its face. */
s32 weather_opening_find_plane(s32 corner, vu0_q *plane) {
    Vars *vars = weather_controller_moby->pvars;
    Path *path;
    s32 side;
    s32 i;

    *plane = join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0, 0x3F800000));
    if (vars->f4E != 0) {
        if (weather_openings_front_visible == 0) {
            return 0;
        }
        side = 1;
    } else {
        if (weather_openings_back_visible == 0) {
            return 0;
        }
        side = 0;
    }
    path = &level_areas->paths[vars->area_index];
    for (i = 0; i < weather_visible_opening_count; i++) {
        Cuboid *box = &level_cuboids[path->cuboid_indices[weather_opening_indices[i]]];

        if (weather_opening_sides[i] == side) {
            f32 reach = weather_opening_reach_margin + box->f7C;

            if (!(reach * reach < weather_opening_distances[i])) {
                s32 acc;
                vu0_q unit;
                vu0_q pos = vu0_turn_point_acc(weather_opening_plane_points[corner], box->m[0], box->m[1], box->m[2],
                                               box->m[3], acc);

                unit = box->m[0];
                vu0_normalize_sum(&unit, vu0_sum_acc(vu0_mul(unit, unit), vu0_ones(), acc));
                *plane = vu0_set_w(unit, vu0_from_quad(vu0_w_float(dot(unit, pos) * -1024.0f)));
                return 1;
            }
        }
    }
    return 0;
}
