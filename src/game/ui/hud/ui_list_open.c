#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_boxes_set_count(s32 param, s32 count);
extern void ui_box_attach_before(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode);
extern void ui_window_set_rect(s32, s32, f32, f32, f32, f32);
extern void ui_windows_set_count(s32 player, s32 count);
extern void ui_window_attach(s32 arg0, s32 arg1, s32 arg2);
extern void ui_list_get_rect(s32, f32 *, f32 *, f32 *, f32 *);
extern void ui_list_highlight_selection(void);
extern void ui_list_layout(s32);
extern u8 ui_lists[];

/* Opens the list widget of a player if closed: picks a selectable row, lays the list out and
   attaches a window and box to it. */
void ui_list_open(s32 context, s32 value) {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    u8 *list;
    s32 s;
    s32 t;
    s32 i;

    list = ui_lists + (context << 9);
    if (list[0x24] == 0) {
        list[0x24] = 1;
        *(s32 *)(list + 0x40) = value;
        if (*(*(u8 **)(list + 0x3C) + *(s32 *)(list + 0x2C) * 12) == 0) {
            for (i = 0; i < *(s32 *)(list + 0x30); i++) {
                if (*(*(u8 **)(list + 0x3C) + i * 12) != 0) {
                    *(s32 *)(list + 0x2C) = i;
                    break;
                }
            }
        }
        ui_list_layout(context);
        s = context << 6;
        t = s + 0x140002;
        ui_window_attach(context, 0, t);
        ui_box_attach_before(context, 0, t, s + 0x140003, 0);
        ui_list_highlight_selection();
        ui_list_get_rect(context, &x0, &y0, &x1, &y1);
        ui_window_set_rect(context, 0, x0, y0, x1, y1);
        ui_windows_set_count(context, 1);
        ui_boxes_set_count(context, 1);
    }
}
