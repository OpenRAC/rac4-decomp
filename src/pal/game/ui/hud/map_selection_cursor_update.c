#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 state;
    u8 pad04[0x18];
    s32 ids[(0x154 - 0x1C) / 4];
    f32 f154;
    s32 f158;
    u8 pad15C[0x10];
    s32 sel;
} MapView;

extern MapView map_views[];
extern f32 map_state[];

extern f32 angle_wrap_floor(f32);
extern s32 ui_color_pulse(f32 *a, s32 b, s32 c, f32 x);
extern u32 ui_player_get_color(s32 a0, s32 a1);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 gui_element_get_position(s32 handle, f32 *a, f32 *b);
extern s32 gui_element_set_rotation(u32 id, f32 amount);
extern s32 gui_element_set_visible(s32 handle, s32 enabled);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_context_current(void);

/* For the local player's record in state 6 with a selection and f158 != -1, shows widgets 0x70009/0x7000A at the
 * selected id's position, turns them by `map_state`[2] and sets their colour; otherwise hides both. */
void map_selection_cursor_update(void)
{
    f32 x;
    f32 y;
    s32 player;
    s32 a;
    s32 b;
    f32 *p;

    player = gui_context_current();
    if (map_views[player].state == 6) {
        if (map_views[player].sel >= 0 && map_views[player].f158 != -1) {
            gui_element_set_visible(0x70009, 1);
            gui_element_set_visible(0x7000A, 1);
            gui_element_get_position(0x70010 + map_views[player].ids[map_views[player].sel] * 8, &x, &y);
            gui_element_set_position(0x70009, x, y);
            gui_element_set_position(0x7000A, x, y);
            gui_element_set_rotation(0x70009, angle_wrap_floor(map_state[2] * 1.2f));
            gui_element_set_rotation(0x7000A, angle_wrap_floor(-(map_state[2] + map_state[2])));
            a = ui_player_get_color(player, 0);
            p = &map_views[player].f154;
            b = ui_player_get_color(player, 1);
            gui_element_set_color(0x70009, ui_color_pulse(p, b, ui_player_get_color(player, 3), 0.02f));
            gui_element_set_color(0x7000A, a);
            return;
        }
    }
    gui_element_set_visible(0x70009, 0);
    gui_element_set_visible(0x7000A, 0);
}
