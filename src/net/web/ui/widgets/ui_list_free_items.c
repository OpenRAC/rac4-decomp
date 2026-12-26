/* cflags: @ee296 -Os -G0 */
#include "common.h"
#include "names/net.h"

extern s32 heap_free(s32 object, s32 pointer_word);
extern void timer_delete(s32 a, s32 b);

/* net: releases the object at 0x27C when set, then passes each non-null word of the table at 0xC0 (count at 0x250) to `heap_free` */
void ui_list_free_items(u8 *list) {
    s32 *var_s0;
    s32 temp_a0;
    s32 temp_v0;
    s32 var_s2;

    temp_a0 = *(s32 *)(list + 0x27C);
    if (temp_a0 != 0) {
        timer_delete(temp_a0, 3);
    }
    var_s2 = 0;
    if (*(s32 *)(list + 0x250) > 0) {
        var_s0 = (s32 *)(list + 0xC0);
        do {
            temp_v0 = *var_s0;
            var_s0++;
            if (temp_v0 != 0) {
                heap_free(*(s32 *)(*(u8 **)(list + 0x80) + 8), temp_v0);
            }
            var_s2 += 1;
        } while (var_s2 < *(s32 *)(list + 0x250));
    }
}
