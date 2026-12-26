/* cflags: -G16 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef void (*Callback)(s32);
typedef struct {
    f32 x, y, width, height;
} Position;
typedef struct {
    u8 enabled;
    u8 unknown1[3];
    const char *text;
    Callback callback;
} MenuEntry;
typedef struct {
    u8 unknown0[0x1F4];
    s32 count;
} State;

Position D_0021F890 = {0.5f, 0.5f, 0.529296875f, 0.048076923936605453f};
Position D_0021F8A0 = {0.25f, 0.25f, 0.41015625f, 0.03846153989434242f};
extern State pause_menu_states[];
extern const Position pause_menu_list_rects[];
extern u8 language_setting[];
extern s32 is_online_game;
extern s32 ui_player_get_layout(s32);
extern void ui_list_set_header_text(s32, const char *);
extern void ui_list_set_geometry(s32, f32, f32, f32, f32);
extern void ui_list_set_header_image(s32, s32);
extern void ui_list_set_items(s32, s32, MenuEntry *);
extern void ui_list_open(s32, Callback);

/* Opens a player's menu list with its title, the rectangle for the current screen layout and the
   collected items. */
void pause_menu_show_list(s32 index, Callback callback, const char *title)
{
    State *state = (State *)((u32)pause_menu_states + (u32)index * 0x1F8);
    const Position *position = (const Position *)((u32)pause_menu_list_rects + (u32)ui_player_get_layout(index) * 16);

    if (language_setting[0] == 4) {
        if (ui_player_get_layout(index) == 2) {
            position = &D_0021F890;
        }
        if (ui_player_get_layout(index) == 4) {
            position = &D_0021F8A0;
        }
    }
    ui_list_set_header_text(index, title);
    ui_list_set_geometry(index, position->x, position->y, position->width, position->height);
    ui_list_set_header_image(index, is_online_game != 1);
    ui_list_set_items(index, state->count, (MenuEntry *)((u32)state + 0x194));
    ui_list_open(index, callback);
}
