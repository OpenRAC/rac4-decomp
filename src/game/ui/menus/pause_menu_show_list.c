#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    u8 enabled;
    u8 pad1[3];
    s32 label;
    s32 callback;
} PauseMenuItem;

typedef struct {
    u8 pad0[0x194];
    PauseMenuItem items[8];
    s32 item_count;
} PauseMenuState;

extern s32 ui_player_get_layout(u32 index);
extern void ui_list_open(s32 arg0, s32 arg1);
extern void ui_list_set_geometry(s32 arg0, f32 x, f32 y, f32 z, f32 w);
extern void ui_list_set_items(s32 slot, s32 count, PauseMenuItem *items);
extern void ui_list_set_header_text(s32 index, const char *text);
extern void ui_list_set_header_image(s32 arg0, s8 arg1);

extern u8 language_setting[];
extern s32 is_online_game;
extern Vec4 pause_menu_list_rects[];
extern PauseMenuState pause_menu_states[];

f32 D_0021F7F0 = 0.5f;
f32 D_0021F7F4 = 0.5f;
f32 D_0021F7F8 = 0.529296875f;
f32 D_0021F7FC = 0.048076923936605453f;
f32 D_0021F800 = 0.25f;
f32 D_0021F804 = 0.25f;
f32 D_0021F808 = 0.41015625f;
f32 D_0021F80C = 0.03846153989434242f;

/* Opens a player's menu list with its title, the rectangle for the current screen layout and the
   collected items. */
void pause_menu_show_list(s32 player, s32 back_callback, const char *title)
{
    PauseMenuState *menu = &pause_menu_states[player];
    Vec4 *rect = &pause_menu_list_rects[ui_player_get_layout(player)];

    if (language_setting[0] == 4) {
        if (ui_player_get_layout(player) == 2) {
            rect = (Vec4 *)&D_0021F7F0;
        }
        if (ui_player_get_layout(player) == 4) {
            rect = (Vec4 *)&D_0021F800;
        }
    }
    ui_list_set_header_text(player, title);
    ui_list_set_geometry(player, rect->x, rect->y, rect->z, rect->w);
    ui_list_set_header_image(player, is_online_game != 1);
    ui_list_set_items(player, menu->item_count, menu->items);
    ui_list_open(player, back_callback);
}
