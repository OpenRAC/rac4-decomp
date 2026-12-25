#include "common.h"

extern void func_004A1010(void *arg0, void *arg1, s32 arg2, s32 arg3);

/* Stores the row draw callback and the sizing-widget offset, clears the selection validator and
   initializes the list. */
void func_004A1140(void *list, void *rows, s32 capacity, s32 draw_row, s32 row_type, s32 size_offset) {
    s32 *words = (s32 *) list;

    words[0xE] = draw_row;
    words[0x12] = size_offset;
    words[0x11] = 0;
    func_004A1010(list, rows, capacity, row_type);
}
