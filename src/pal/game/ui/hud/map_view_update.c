/* cflags: @divpad -mvu0-use-vf0-vf1 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    f32 x;
    f32 y;
} Pair;

typedef struct {
    s32 kind;
    u8 pad4[0x14];
    s32 f18;
    u8 pad1C[0x100];
    Pair place;
    f32 half[2];
    u8 pad12C[0x10];
    f32 angle;
    f32 scale;
    f32 speed;
    u8 pad148[0x10];
    s32 selected;
    u8 pad15C[0x14];
} MapView;

typedef struct {
    f32 low;
    f32 high;
} Scale;

typedef struct {
    s16 kind;
    u8 pad2[6];
    f32 x;
    f32 y;
    u8 pad10[0xC];
} MapMark;

typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 half_width;
    f32 half_height;
} Bounds;

typedef struct {
    f32 x;
    f32 y;
    u8 pad8[0x468];
} Heading;

typedef struct {
    u8 pad0[0x250];
    vu0_q velocity;
} Vehicle;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0xA0];
    vu0_q velocity;
    u8 pad160[0x2D94];
    Vehicle *vehicle;
} Player;

extern MapView map_views[];
extern MapMark map_marks[];
extern Bounds map_state;
extern Heading D_0022A110[];
extern const Scale map_view_zoom_scales[];
extern s32 current_level;
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern s32 ui_player_get_layout(s32);
extern s32 map_mark_is_selectable(s32);
extern void map_ease_value(f32 *, f32);
extern void gui_element_get_size(s32, f32 *, f32 *);
extern s32 gui_context_current_pal(void);
extern Player *local_hero_get_pal(s32);

/* The length of a vector in the xy plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The part of a whole that a value is. */
static __inline__ f32 part_of(f32 value, f32 whole) {
    return value / whole;
}

/* The x and y of a direction. */
static __inline__ f32 load_x(const Heading *p) {
    return vu0_load_f(&p->x);
}

static __inline__ f32 load_y(const Heading *p) {
    return vu0_load_f(&p->y);
}

/* Moves and scales the player's map: around the player, or so that every shown player fits on it. */
void map_view_update(s32 snap) {
    s32 player_index = gui_context_current_pal();
    Player *hero = local_hero_get_pal(player_index);
    s32 zoom = ui_player_get_layout(player_index);
    f32 x, y, scale, angle;

    if (map_views[player_index].selected == -1) {
        if (map_views[player_index].kind == 2 && current_level != 41 && current_level != 61) {
            f32 speed = hero->vehicle != 0 ? length_xy(hero->vehicle->velocity) : length_xy(hero->velocity);

            speed = part_of(speed, 0.14500001f);
            speed = speed > 1.0f ? 1.0f : speed;
            speed = speed < 0.0f ? 0.0f : speed;
            scale = lerp_float_pal(map_view_zoom_scales[zoom].low, map_view_zoom_scales[zoom].high, speed);
        } else {
            scale = map_view_zoom_scales[zoom].low;
        }
        angle = angle_sub_pal(1.57079637f, math_atan2_pal(load_x(&D_0022A110[player_index]), load_y(&D_0022A110[player_index])));
        x = vec_x(hero->pos);
        y = vec_y(hero->pos);
    } else {
        f32 left = map_state.x + map_state.half_width;
        f32 right = map_state.x - map_state.half_width;
        f32 top = map_state.y + map_state.half_height;
        f32 bottom = map_state.y - map_state.half_height;
        f32 width, height;
        f32 window_width, window_height;
        s32 upright, window_upright;
        u8 turned;
        s32 i;

        angle = 0.0f;
        for (i = 0; i < 64; i++) {
            if (map_mark_is_selectable(i) || i == map_views[player_index].f18) {
                right = map_marks[i].x > right ? map_marks[i].x : right;
                left = map_marks[i].x < left ? map_marks[i].x : left;
                bottom = map_marks[i].y > bottom ? map_marks[i].y : bottom;
                top = map_marks[i].y < top ? map_marks[i].y : top;
            }
        }
        width = right - left;
        height = bottom - top;
        width += 100.0f;
        height += 100.0f;
        height *= 1.33333f;
        x = (left + right) * 0.5f;
        y = (top + bottom) * 0.5f;
        gui_element_get_size(0x70001, &window_width, &window_height);
        upright = width / height < 1.0f;
        window_upright = window_width / window_height < 1.0f;
        turned = upright ^ window_upright;
        if (turned) {
            f32 swap = width;

            angle = 1.57079637f;
            width = height;
            height = swap;
        }
        if (width / height > window_width / window_height) {
            scale = width / window_width;
        } else {
            scale = height / window_height;
        }
        scale = scale < map_view_zoom_scales[zoom].low ? map_view_zoom_scales[zoom].low : scale;
    }
    if (snap != 0) {
        map_views[player_index].scale = scale;
        map_views[player_index].place.x = x;
        map_views[player_index].place.y = y;
        map_views[player_index].angle = angle;
    } else {
        f32 step;

        if (map_views[player_index].scale < scale) {
            math_approach_accel(&map_views[player_index].scale, &map_views[player_index].speed, scale, 0.72f, 0.72f, 6.0f);
        } else if (map_views[player_index].scale > scale) {
            math_approach_accel(&map_views[player_index].scale, &map_views[player_index].speed, scale, 2.16f, 2.16f, 18.0f);
        }
        map_ease_value(&map_views[player_index].place.x, x);
        map_ease_value(&map_views[player_index].place.y, y);
        angle = angle_sub_pal(angle, map_views[player_index].angle);
        step = 0.0f;
        map_ease_value(&step, angle);
        map_views[player_index].angle = angle_add_pal(map_views[player_index].angle, step);
    }
    gui_element_get_size(0x70001, &map_views[player_index].half[0], &map_views[player_index].half[1]);
    map_views[player_index].half[0] *= 0.5f;
    map_views[player_index].half[1] *= 0.5f;
}
