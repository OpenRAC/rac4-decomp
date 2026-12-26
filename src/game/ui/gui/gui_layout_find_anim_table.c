#include "common.h"
#include "names/game.h"

extern s32 gui_layout_read_word(s32 *arg0);
extern char *gui_layout_open(char *data, u32 *id);

/* Finds the table for arg0, then returns arg0 plus the word `gui_layout_read_word` reads from its entry, or 0. */
s32 gui_layout_find_anim_table(s32 arg0) {
    u32 id;
    s32 var_s0;
    s32 count;
    s32 found;

    var_s0 = (s32)gui_layout_open((char *)arg0, &id);
    if (var_s0 != 0) {
        count = gui_layout_read_word((s32 *)var_s0);
        var_s0 += 4;
        found = gui_layout_read_word((s32 *)(var_s0 + (count << 2)));
        if (found == 0) {
            return 0;
        }
        var_s0 = found + arg0;
    }
    return var_s0;
}
