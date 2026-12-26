#include "common.h"
#include "names/game.h"

extern s32 gui_layout_read_int(s32 *arg0);
extern s32 gui_layout_read_word(s32 *arg0);
extern s32 gui_layout_find_anim_table(s32 arg0);

/* Returns the address of entry index of the offset table found by `gui_layout_find_anim_table` in the layout
   data, or 0 when out of range. */
s32 gui_layout_get_anim(s32 layout, s32 index) {
    s32 entry;
    s32 count;

    entry = gui_layout_find_anim_table(layout);
    if (entry != 0) {
        count = gui_layout_read_int((s32 *)entry);
        entry += 4;
        if (index < count && index >= 0) {
            entry = gui_layout_read_word((s32 *)(entry + (index << 2))) + layout;
        } else {
            entry = 0;
        }
    }
    return entry;
}
