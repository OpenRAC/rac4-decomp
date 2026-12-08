/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: BYTES 239/400 (78 words differ).
 *
 * Best complete-size candidate: p2.c, BYTES 239/400 (78 words differ), native PAL main
 * net.text only. It uses shared NetTextContext, verifies the temporary copy fits, and treats
 * words 0x10C and 0x110 as floating-point representations via byte copies. The first safe
 * variant was 420 bytes with the O2 profile. The Os candidate still differs in the frame local
 * order, saved registers, copy/zero terminator scheduling, floating-point store
 * representation, and parser exits.
 *
 * Retail clears 128 bytes and then ends its temporary copy with a byte store at end - start.
 * No comparison against 128 protects either operation here. The scanner tests the context
 * capacity at 0xB8, and observed callers limit text by that capacity. This establishes no
 * 127-byte bound for the span. The retained draft can therefore overrun the temporary. A
 * proven maximum segment length would unblock exact work; separately changing the shared 0x10C
 * field to float and exposing a float at 0x110 should be audited against all current callers
 * before landing. The current header's f10C remains unchanged in this scratch pass.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EFA604__pal nonmatching/pal/net/func_01EFA604.c --diff
 */
#include "pal/net_text_layout.h"

extern s32 func_01EFA794(u8 *, u8 *, s32 *, s32 *, s32 *);
extern void *func_0011A518(void *, s32, s32);
extern void *func_0011A370(void *, const void *, s32);
extern void func_01EFA92C(u8 *, s32, s32 *);
extern s32 func_01EFA964(u8 *, s32);
extern f32 func_01EFB224(u8 *, s32, u8 *, s32, s32);

/* Counts text lines, saving the final cursor position. */
s32 func_01EFA604__pal(NetTextContext *context, u8 *text, s32 *cursor)
{
    s32 start = 0;
    s32 end = 0;
    s32 count = 1;
    s32 resource = (s32)context->f80->f0;
    s32 result;
    f32 limit;
    f32 width;

    while ((result = func_01EFA794((u8 *)context, text, &start, &end, cursor)) > 0) {
        u8 buf[0x80];
        u32 length = (u32)end - (u32)start;
        if (start < 0 || length >= sizeof(buf)) {
            break;
        }
        func_0011A518(buf, 0, sizeof(buf));
        func_0011A370(buf, text + start, length);
        buf[length] = 0;

        width = func_01EFB224((u8 *)context, resource, text, start, end);
        __builtin_memcpy(&limit, context->pad110, sizeof(limit));
        {
            f32 current;
            __builtin_memcpy(&current, &context->f10C, sizeof(current));
            width += current;
        }
        if (limit < width) {
            func_01EFA92C((u8 *)context, start, cursor);
            if (func_01EFA964((u8 *)context, *cursor) == 0) {
                goto done;
            }
            count++;
        } else if ((u32)result - 2 >= 2U) {
            __builtin_memcpy(&context->f10C, &width, sizeof(width));
        } else {
            if (func_01EFA964((u8 *)context, *cursor) == 0) {
                break;
            }
            if (result != 3) {
                (*cursor)++;
            }
            if (text[*cursor] != 0) {
                count++;
            }
        }
    }
done:
    context->fD8 = *cursor;
    return count;
}
