/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

/* A player's menu: its places, the place of the free pointer and the chosen place, -1 for none. */
typedef struct {
    u8 pad000[0x1C];
    s32 places[64];
    u8 pad11C[8];
    f32 x;
    f32 y;
    u8 pad12C[0x40];
    s32 chosen;
} Menu;

extern Menu map_views[];

extern s32 map_mark_is_selectable(s32);
extern f32 math_cos(f32);
extern void gui_element_get_position(s32, f32 *, f32 *);
extern s32 gui_context_current(void);

/* The products of the lanes of two vectors. */
static __inline__ void multiply(vu0_q *out, vu0_q a, vu0_q b) {
    *out = vu0_mul(a, b);
}

/* The difference of two vectors. */
static __inline__ void subtract(vu0_q *out, vu0_q a, vu0_q b) {
    *out = vu0_sub_xyz(a, b);
}

/* The sum of the lanes x, y and z, in x of a vector of ones. */
static __inline__ void add_up(vu0_q *out, vu0_q v) {
    *out = vu0_reduce_scheduled_xyz(v, vu0_ones());
}

/* Copies a vector. */
static __inline__ void set_to(vu0_q *out, vu0_q v) {
    *out = v;
}

/* The length of a vector on the screen. */
static __inline__ f32 length_of(const vu0_q *at) {
    vu0_q v = *at;
    vu0_q saved[2];
    vu0_q products;

    multiply(&products, v, v);
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(products), saved));
}

/* The dot product of two vectors. */
static __inline__ f32 dot_of(const vu0_q *at, vu0_q b) {
    vu0_q a = *at;
    vu0_q saved[2];
    vu0_q products;

    multiply(&products, a, b);
    add_up(&saved[0], products);
    return vu0_read_x(saved[0]);
}

/* A vector on the screen made one unit long. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    set_to(&r, v);
    vu0_unit_xy(&r);
    return r;
}

/* A point of the screen. */
static __inline__ vu0_q point_at(const f32 *x, const f32 *y) {
    vu0_q xy = vu0_load_pair(*x, *y);
    vu0_q zw = vu0_pair_const_q(0, 0);

    return vu0_join(xy, zw);
}

/* Whether a place of the menu can be chosen. */
static __inline__ s32 is_open(s32 place) {
    s32 open = map_mark_is_selectable(place) != 0;

    return (u8)open;
}

/* Whether nothing has been found yet. */
static __inline__ s32 is_none(s32 place) {
    s32 none = place < 0;

    if (none) {
        return 1;
    }
    return 0;
}

/* Where a place of a player's menu is on the screen. */
static __inline__ void place_of(s32 player, s32 i, f32 *x, f32 *y) {
    gui_element_get_position(0x70010 + map_views[player].places[i] * 8, x, y);
}

/* The way from one point of the screen to another. */
static __inline__ vu0_q way_to(vu0_q from, const f32 *x, const f32 *y) {
    vu0_q to, way;

    set_to(&to, point_at(x, y));
    subtract(&way, to, from);
    return way;
}

/* How much of a unit vector lies in a direction. */
static __inline__ f32 part_in(vu0_q v, vu0_q direction) {
    vu0_q unit = unit_of(v);

    return dot_of(&unit, direction);
}

/* Whether a direction is more than 85 degrees off. */
static __inline__ s32 is_off(f32 part) {
    s32 off = part < math_cos(1.4835298f);

    return (u8)off;
}

/* A distance, longer for a direction that is not straight ahead. */
static __inline__ f32 further(f32 far, f32 ahead, f32 part) {
    return far + (ahead - part) * 0.25f;
}

/* Moves the choice of a menu to the nearest place in the direction of the pad's buttons; says whether there is one. */
s32 map_selection_move(s32 pad) {
    s32 player = gui_context_current();
    vu0_q way, front, from, to;
    vu0_q pair = vu0_pair_const_q(0, 0);
    f32 x, y, to_x, to_y;
    f32 least;
    s32 best, chosen, i;

    way = vu0_join(pair, pair);
    if (pad & 0x8000) {
        way = vu0_set_x(way, vu0_const_x(0xBF800000));
    } else if (pad & 0x2000) {
        way = vu0_set_x(way, vu0_const_x(0x3F800000));
    }
    if (pad & 0x1000) {
        way = vu0_set_y(way, vu0_const_x(0xBF800000));
    } else if (pad & 0x4000) {
        way = vu0_set_y(way, vu0_const_x(0x3F800000));
    }
    front = unit_of(way);
    chosen = 0;
    if (map_views[player].chosen < 0) {
        chosen = 1;
        x = map_views[player].x;
        y = map_views[player].y;
    } else {
        gui_element_get_position(0x70010 + map_views[player].places[map_views[player].chosen] * 8, &x, &y);
    }
    from = point_at(&x, &y);
    least = 0.0f;
    best = -1;
    for (i = 0; i < 64; i++) {
        if (is_open(i)) {
            f32 far;

            place_of(player, i, &to_x, &to_y);
            to = way_to(from, &to_x, &to_y);
            far = length_of(&to);
            if (far <= 0.0f && !chosen) {
                continue;
            }
            if (!chosen) {
                f32 part = part_in(to, front);

                if (is_off(part)) {
                    continue;
                }
                far = further(far, 1.0f, part);
            }
            if (is_none(best) || far < least) {
                least = far;
                best = i;
            }
        }
    }
    if (best >= 0) {
        map_views[player].chosen = best;
        return 1;
    }
    return 0;
}
