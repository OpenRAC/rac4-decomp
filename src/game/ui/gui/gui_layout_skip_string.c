#include "common.h"
#include "names/game.h"

extern s32 gui_align_up(s32 arg0, s32 arg1);

/* Skips a zero-terminated string of at most arg1 bytes and returns the next 4-byte aligned
   address, or 0 when no terminator is found. */
s32 gui_layout_skip_string(u8 *data, u32 limit) {
    u32 i = 0;
    u8 *p;

    if (limit != 0) {
loop:
        p = data + i;
        i++;
        if (*p == 0) {
            return gui_align_up((s32)(p + 1), 4);
        }
        if (i < limit) {
            goto loop;
        }
    }
    return 0;
}
