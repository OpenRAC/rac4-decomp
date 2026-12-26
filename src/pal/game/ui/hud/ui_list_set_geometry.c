#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct {
    char pad[0x14];
    f32 x, y, w, h;
    u8 active;
    char gap[7];
    s32 choice;
    char rest[0x1D0];
} State;
extern State ui_lists[];
extern void ui_list_layout(s32), ui_list_get_rect(s32, f32 *, f32 *, f32 *, f32 *), ui_list_get_row_rect(s32, s32, f32 *, f32 *, f32 *, f32 *), ui_window_set_rect(s32, s32, f32, f32, f32, f32), ui_box_set_rect(s32, s32, s32, f32, f32, f32, f32);
/* Stores a list's center, width and row height and, if its header image is on, lays it out
   again. */
void ui_list_set_geometry(s32 context, f32 x, f32 y, f32 width, f32 row_height)
{
    f32 c, d;
    State *list = ui_lists + context;
    list->x = x;
    list->y = y;
    list->w = width;
    list->h = row_height;
    if (list->active) {
        ui_list_layout(context);
        ui_list_get_rect(context, &x, &y, &c, &d);
        ui_window_set_rect(context, 0, x, y, c, d);
        ui_list_get_row_rect(context, list->choice, &x, &y, &c, &d);
        ui_box_set_rect(context, 0, 0, x, y, c, d);
    }
}
