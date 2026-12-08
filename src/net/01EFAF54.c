/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "pal/net_text_layout.h"

extern void func_01EFA118(void *, s8, s32);

/* Moves the cursor to the saved column; if the current line starts after it, scrolls up or steps to the previous line. */
void func_01EFAF54(u8 *arg0)
{
    NetTextContext *context = (NetTextContext *)arg0;
    s32 line;
    s32 col;

    line = *(s32 *)(arg0 + 0xF4);
    col = *(s32 *)(arg0 + 0xDC);
    *(s32 *)(arg0 + 0xD4) = col;
    if (col < *(s16 *)(*(s32 *)(arg0 + 0x118) + line * 0xC)) {
        if (line == *(s32 *)(arg0 + 0xF0)) {
            func_01EFA118(arg0, -0x7F, 1);
            return;
        }
        *(s32 *)(arg0 + 0xF4) = line - 1;
        func_01EFAA2C(context, (s32)context->f80->f0);
    }
}
