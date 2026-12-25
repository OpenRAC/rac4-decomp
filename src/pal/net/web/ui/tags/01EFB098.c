/* cflags: @ee296 -Os -G0 */
#include "pal/net_text_layout.h"

extern void func_01EFA118__pal(void *, s8, s32);

/* Moves the text area's cursor to the position at +0xE4, going up a line or scrolling when it
   falls before the current line. */
void func_01EFB098__pal(NetTextContext *tag) {
    s32 line = tag->fF4;
    NetTextLine *lines = tag->f118;
    s32 cursor = tag->fE4;
    tag->fD4 = cursor;
    if (cursor < lines[line].f0) {
        if (line > 0) {
            if (line == tag->fF0) {
                func_01EFA118__pal(tag, -0x7F, 1);
                return;
            } else {
                tag->fF4 = line - 1;
                func_01EFAA2C(tag, (s32)tag->f80->f0);
                return;
            }
        }
    } else {
        func_01EFAA2C(tag, (s32)tag->f80->f0);
    }
}
