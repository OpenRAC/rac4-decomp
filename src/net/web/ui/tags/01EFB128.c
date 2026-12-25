/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "pal/net_text_layout.h"
#include "names/net.h"

extern char D_0019D240[];
extern void assert_fail(char *arg0, s32 arg1);
extern void func_01EFA118(void *, s8, s32);

/* Moves the text area's cursor to the position at +0xE8, going down a line or scrolling when it
   passes the current line's end. */
void func_01EFB128(u8 *tag)
{
    NetTextContext *context = (NetTextContext *)tag;
    s32 cursor;
    s32 line;
    s32 first_line;

    cursor = *(s32 *)(tag + 0xE8);
    *(s32 *)(tag + 0xD4) = cursor;
    if (cursor < 0) {
        assert_fail(D_0019D240, 0x63C);
    }
    line = *(s32 *)(tag + 0xF4);
    if (*(s16 *)(*(s32 *)(tag + 0x118) + line * 0xC + 2) < *(s32 *)(tag + 0xE8)) {
        first_line = *(s32 *)(tag + 0xF0);
        if (line < first_line + *(s32 *)(tag + 0xFC) - 1) {
            if (line == first_line + *(s32 *)(tag + 0x100)) {
                func_01EFA118(tag, 0x7F, 1);
                return;
            }
            *(s32 *)(tag + 0xF4) = line + 1;
            if (*(s32 *)(tag + 0xF4) >= *(s32 *)(tag + 0xBC)) {
                assert_fail(D_0019D240, 0x649);
            }
            func_01EFAA2C(context, (s32)context->f80->f0);
            return;
        }
        return;
    }
    func_01EFAA2C(context, (s32)context->f80->f0);
    cursor = *(s32 *)(tag + 0xE8);
}
