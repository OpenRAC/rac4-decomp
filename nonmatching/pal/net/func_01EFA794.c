/* cflags: @ee296 -O2 -G0 -mno-split-addresses -Wa,-mips4 */
/*
 * PAL near match. SIZE ours 396 / disc 408.
 *
 * Each width-check path and the character reload are placed differently before the final trimming call.
 * The cursor starts within the text buffer, and the caller supplies valid row bounds, positive capacity, and storage for the active row range.
 * 0/4 checked references match at their offsets. 4/4 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EFA794 nonmatching/pal/net/func_01EFA794.c --diff
 */
#include "common.h"

typedef struct {
    s16 start;
    s16 end;
    u8 pad04[8];
} TextRange;

typedef struct {
    u8 pad00[0xB8];
    s32 capacity;
    u8 padBC[0x10];
    s32 cursor;
    s32 row;
    u8 padD4[0x3C];
    f32 width;
    u8 pad114[4];
    TextRange *ranges;
} TextLayout;

extern s32 func_01EFB4E8(TextLayout *, u8 *, s32, s32, f32);
extern s32 func_01EFB540(TextLayout *, u8 *, s32, s32, f32);

/* Find the next break within the measured line width. */
s32 func_01EFA794(TextLayout *layout, u8 *text, s32 *start, s32 *end, s32 *cursor)
{
    s32 status = 1;

    if (cursor == NULL)
        cursor = &layout->cursor;

    *start = *cursor;
    *end = *start;
    for (;;) {
        s32 position = *cursor;
        s32 c = (s8)text[position];

        if (c == 0 || position == layout->capacity - 1) {
            if (func_01EFB4E8(layout, text, *start, position, layout->width) == 0) {
                status = *cursor != *start;
                break;
            }
            goto trim;
        }
        if (c == ' ' && position != *start) {
            if (func_01EFB4E8(layout, text, *start, position, layout->width) == 0)
                break;
            goto trim;
        }
        if (c == '\n' || c == '\r') {
            if (func_01EFB4E8(layout, text, *start, position, layout->width) == 0) {
                status = 2;
                break;
            }
            goto trim;
        }
        *cursor = position + 1;
    }

    layout->ranges[layout->row].end = *cursor;
    goto finish;

trim:
    status = 3;
    *cursor = func_01EFB540(layout, text, *start, *cursor, layout->width);
finish:
    *end = *cursor;
    return status;
}
