/* cflags: -G0 */
#include "common.h"
#include "names/game.h"

extern s32 gui_layout_read_word();

/* Reads a layout section word: its upper half goes to *type (the type) and its lower half to
   *count (the count). */
void gui_layout_read_section(s32 data, s32 type, s32 count) {
    s32 word = gui_layout_read_word();
    (*(s32 *)((type + 0))) = ((u32)word >> 0x10);
    (*(s32 *)((count + 0))) = (word & 0xFFFF);
}
