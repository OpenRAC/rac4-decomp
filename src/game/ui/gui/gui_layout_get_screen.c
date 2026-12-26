#include "common.h"
#include "names/game.h"

extern s32 gui_layout_open(s32 arg0, s32 arg1);
extern s32 gui_layout_read_word(s32 *arg0);

/* Opens the layout and returns the address of screen arg1 from its offset table; an index out of
   range returns the position after the count. */
s32 gui_layout_get_screen(s32 layout, u32 index, s32 header_flags) {
    s32 entry;
    s32 count;

    entry = gui_layout_open(layout, header_flags);
    if (entry != 0) {
        count = gui_layout_read_word(entry);
        entry += 4;
        if (index < count) {
            entry = layout + gui_layout_read_word(entry + (index << 2));
        }
    }
    return entry;
}
