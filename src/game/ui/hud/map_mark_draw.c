/* cflags: -mvu0-use-vf0-vf2 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[0x2EF0];
    Moby *moby;
} Player;

typedef struct {
    s16 kind;
    s32 owner;
    f32 x;
    f32 y;
    f32 angle;
    Moby *moby;
    s16 age;
} Mark;

typedef struct {
    s32 icon;
    u8 pad4[8];
    u8 flags;
    u8 padD[3];
} Kind;

typedef struct {
    u8 pad0[0x1C];
    s32 slots[64];
    u8 pad11C[0x124 - 0x11C];
    f32 centerX;
    f32 centerY;
    f32 left;
    u8 pad130[4];
    f32 top;
    u8 pad138[4];
    f32 angle;
    u8 pad140[8];
    s32 selected;
    u8 pad14C[4];
    f32 pulse;
    u8 pad154[0x170 - 0x154];
} View;

typedef struct {
    u8 pad0[0x31];
    u8 f31;
} MatchRules;

extern Mark map_marks[];
extern View map_views[];
extern Kind map_mark_kinds[];
extern f32 map_mark_widths[];
extern f32 map_mark_ping_sizes[];
extern MatchRules *match_rules;
extern s32 is_online_game;
extern s32 game_state;
extern u8 screen_mirror_enabled;

extern s32 gui_context_current(void);
extern s32 ui_player_get_layout(u32);
extern Player *local_hero_get(s32);
extern void map_world_to_screen(f32 *, f32, f32);
extern s32 gui_element_get_size(s32, f32 *, f32 *);
extern s32 ui_player_get_layout_forward(s32);
extern s32 point_clamp_to_octagon(f32 *, s32, f32, f32, f32, f32, f32);
extern s32 func_00512748(Player *);
extern s32 gui_element_set_visible(s32, s32);
extern s32 map_mark_get_color(s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_alpha(u32, f32);
extern s32 gui_element_set_color(s32, s32);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 gui_element_set_rotation(s32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 math_atan2(f32, f32);
extern s32 ui_color_pulse(f32 *, s32, f32, s32);

/* The squared distance between two points on the ground plane. */
static __inline__ f32 distance2_xy(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q d = vu0_sub_xyz(a, b), sum;

    d = vu0_set_z(d, vu0_const_x(0));
    sum = vu0_sum_xy(vu0_square(d));
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Draws one mark of the map in a widget slot: position, size, color, icon and angle; the selected one gets an arrow towards it. */
void map_mark_draw(s32 mark, s32 widget_slot) {
    f32 point[2];
    f32 width, height, margin;
    s32 player = gui_context_current();
    f32 age = map_marks[mark].age / 30.0f;
    f32 size = map_mark_ping_sizes[ui_player_get_layout(player)] * (2.0f - age);
    Player *hero = local_hero_get(player);
    s32 visible, color, flags, icon, kind;

    map_world_to_screen(point, map_marks[mark].x, map_marks[mark].y);
    gui_element_get_size(0x70001, &width, &height);
    margin = map_mark_widths[ui_player_get_layout_forward(player)] * 0.5f;
    visible = point_clamp_to_octagon(point, map_mark_kinds[map_marks[mark].kind].flags & 1, 0.0f, 0.0f, width, height, margin);
    if (is_online_game == 1 && map_marks[mark].kind == 0) {
        Player *local = local_hero_get(player);

        if (match_rules->f31 != 1 && func_00512748(local) != map_marks[mark].owner && map_marks[mark].owner != 10) {
            if (match_rules->f31 == 0 || (match_rules->f31 == 2 && distance2_xy(map_marks[mark].moby->position, local->moby->position) > 400.0f)) {
                visible = 0;
            }
        }
    }
    if (visible != 0) {
        map_views[player].slots[mark] = widget_slot;
        gui_element_set_visible(widget_slot * 8 + 0x70010, 1);
        color = map_mark_get_color(mark);
        kind = map_marks[mark].kind;
        icon = map_mark_kinds[kind].icon;
        flags = map_mark_kinds[kind].flags;
        if (kind == 0 && map_marks[mark].moby != hero->moby) {
            if (is_online_game != 1) {
                flags &= 0xF7;
                icon = 0x7580;
            } else {
                size *= 0.75f;
            }
        }
        gui_element_set_position(widget_slot * 8 + 0x70010, point[0] + map_views[player].left, point[1] + map_views[player].top);
        gui_element_set_size(widget_slot * 8 + 0x70010, size, size * 1.33333f);
        gui_element_set_alpha(widget_slot * 8 + 0x70010, age);
        gui_element_set_color(widget_slot * 8 + 0x70010, color);
        gui_element_set_image_index(widget_slot * 8 + 0x70010, icon);
        if (flags & 8) {
            f32 angle = map_marks[mark].angle;

            if (screen_mirror_enabled != 0) {
                angle = -angle_sub(map_views[player].angle, angle);
            } else {
                angle = angle_add(map_views[player].angle, angle);
            }
            gui_element_set_rotation(widget_slot * 8 + 0x70010, angle);
        } else {
            gui_element_set_rotation(widget_slot * 8 + 0x70010, 0.0f);
        }
        if (mark == map_views[player].selected && game_state != 4) {
            color = ui_color_pulse(&map_views[player].pulse, color, 0.07f, 0x80FFFFFF);
            gui_element_set_color(widget_slot * 8 + 0x70010, color);
            if (visible == 1) {
                vu0_q dir;
                f32 angle;

                dir = pcpyld_asm(0, vu0_xy_mixed(point[0] - map_views[player].centerX, point[1] - map_views[player].centerY));
                vu0_unit_xy(&dir);
                angle = angle_sub(-math_atan2(vec_x(dir), vec_y(dir)), 1.5707964f);
                dir = vu0_scale_xyz(dir, vu0_const_x(0x3CF5C28F));
                gui_element_set_visible(0x7000E, 1);
                gui_element_set_rotation(0x7000E, angle);
                gui_element_set_position(0x7000E, point[0] + map_views[player].left + vec_x(dir), point[1] + map_views[player].top + vec_y(dir));
            }
        }
    } else {
        map_views[player].slots[mark] = -1;
        gui_element_set_visible(widget_slot * 8 + 0x70010, 0);
    }
}
