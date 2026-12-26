#include "common.h"
#include "names/game.h"

extern void ui_list_init(void *arg0, void *arg1, s32 arg2, s32 arg3);

/* Stores the row draw callback and the sizing-widget offset, clears the selection validator and
   initializes the list. */
void ui_list_init_with_callback(void *list, void *rows, s32 capacity, s32 draw_row, s32 row_type, s32 size_offset) {
    s32 *words = (s32 *) list;

    words[0xE] = draw_row;
    words[0x12] = size_offset;
    words[0x11] = 0;
    ui_list_init(list, rows, capacity, row_type);
}
