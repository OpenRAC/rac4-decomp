#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_box_detach(s32, s32, s32, s32);
extern void ui_window_detach(s32, s32, s32);
extern u8 ui_lists_short[];

/* Closes a context's list if it is open, clearing the selection and detaching its window and
   box. */
void ui_list_close(s32 context) {
    s32 element_id;
    u8 *list;

    list = ui_lists_short + (context << 9);
    if (list[0x24] != 0) {
        list[0x24] = 0;
        *(s32 *)(list + 0x2C) = -1;
        element_id = (context << 6) + 0x140002;
        ui_window_detach(context, 0, element_id);
        ui_box_detach(context, 0, element_id, 0);
    }
}
