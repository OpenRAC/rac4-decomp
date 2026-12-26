/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x4E];
    u8 f4E;
    u8 pad4F[5];
    s32 area_set_index;
} WeatherOpeningVars;

typedef struct {
    u8 pad0[0xAC];
    WeatherOpeningVars *vars;
} Moby;

typedef struct {
    u8 pad0[0x30];
    vu0_q pos;
    vu0_q matrix[3];
    u8 pad70[0x10];
} Area;

typedef struct {
    u8 pad0[0x20];
    s32 *list;
    u8 pad24[0xC];
} Set;

typedef struct {
    u8 pad0[0x20];
    Set sets[1];
} Sets;

Moby *weather_controller_moby = 0;
s32 weather_visible_opening_count = 0;
extern Sets *level_areas;
extern Area *level_cuboids[2];
extern vu0_q camera_position[];
extern s32 weather_opening_indices[];
extern u8 weather_opening_sides[];

/* Whether a point in an area's own axes lies inside its unit box. */
static __inline__ s32 inside_box(vu0_q v) {
    s32 inside = 0;
    f32 x = vec_x(v);

    if (x < 1.0f && x > -1.0f) {
        f32 y = vec_y(v);

        if (y < 1.0f && y > -1.0f) {
            f32 z = vec_z(v);

            if (z < 1.0f && z > -1.0f) {
                inside = 1;
            }
        }
    }
    return inside;
}

/* The same for the y and z axes alone. */
static __inline__ s32 near_edge(vu0_q v) {
    s32 found = 0;
    f32 y = vec_y(v);

    if (y < 1.0f && y > -1.0f) {
        f32 z = vec_z(v);

        if (z < 1.0f && z > -1.0f) {
            found = 1;
        }
    }
    return found;
}

/* Stores a vector through its address. */
static __inline__ void put_v(vu0_q *p, vu0_q v) {
    *p = v;
}

/* Whether the line from the view point to area j crosses another area of the set at its middle plane, without the view point lying in
 * that area. seen is the view point again, for the point where the line crosses. */
s32 weather_opening_is_blocked(s32 index) {
    WeatherOpeningVars *vars = weather_controller_moby->vars;
    Set *set;
    Area *target;
    s32 i;
    s32 *order;
    s32 own;

    if ((vars->f4E && !weather_opening_sides[index]) || (!vars->f4E && weather_opening_sides[index])) {
        return 1;
    }
    order = weather_opening_indices;
    own = order[index];
    set = &level_areas->sets[vars->area_set_index];
    target = &level_cuboids[0][set->list[own]];
    for (i = 0; i < weather_visible_opening_count; i++, order++) {
        Area *area;
        vu0_q view, seen, away;

        if (i == index) continue;
        area = &level_cuboids[0][set->list[*order]];
        put_v(&view, vu0_turn(vu0_sub_xyz(camera_position[0], area->pos), area->matrix));
        put_v(&seen, view);
        if (!(inside_box(view) & 0xFF)) {
            f32 x;
            f32 end;

            away = vu0_turn(vu0_sub_xyz(target->pos, area->pos), area->matrix);
            x = vec_x(view);
            end = vec_x(away);

            if (!(0.0f <= x * end)) {
                vu0_lerp_dead(seen, vu0_float_x(x / (end - x)));
                if (near_edge(view) & 0xFF) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
