/* Not matching yet: SIZE ours 388 / disc 408 (tools/try_func.py func_01EFA794 --diff). Not part of the build. */
/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct {
    u16 f0;
    u16 end;
    u8 pad4[8];
} Line;

typedef struct {
    u8 pad0[0xB8];
    s32 size;
    u8 padBC[0x10];
    s32 pos;
    s32 line;
    u8 padD4[0x3C];
    f32 width;
    u8 pad114[4];
    Line *lines;
} Box;

extern s32 func_01EFB4E8(Box *box, s8 *text, s32 start, s32 end, f32 limit);
extern s32 func_01EFB540(Box *box, s8 *text, s32 start, s32 end, f32 limit);

/* Advances from the position (the given one, else the box's own) to the next place the text has to
   break, giving the piece's start and end. Returns 1 at a space, 2 at a newline, 3 when the piece had
   to be cut to fit, else whether anything was left. */
s32 func_01EFA794(Box *box, s8 *text, s32 *start, s32 *end, s32 *pos) {
    s32 result = 1;
    s32 *at;
    s32 value;
    s32 i;
    s8 c;

    if (pos != 0) {
        value = *pos;
        at = pos;
    } else {
        at = &box->pos;
        value = box->pos;
    }
    *start = value;
    *end = *start;
    for (;;) {
        i = *at;
        c = text[i];
        if (c == 0 || i == box->size - 1) {
            if (func_01EFB4E8(box, text, *start, *at, box->width) != 0) {
                *at = func_01EFB540(box, text, *start, *at, box->width);
                result = 3;
                goto done;
            }
            result = *at != *start;
            break;
        }
        if (c == ' ' && i != *start) {
            if (func_01EFB4E8(box, text, *start, *at, box->width) != 0) {
                *at = func_01EFB540(box, text, *start, *at, box->width);
                result = 3;
                goto done;
            }
            break;
        }
        if (c == '\n' || c == '\r') {
            if (func_01EFB4E8(box, text, *start, *at, box->width) != 0) {
                *at = func_01EFB540(box, text, *start, *at, box->width);
                result = 3;
                goto done;
            }
            result = 2;
            break;
        }
        *at = i + 1;
    }
    box->lines[box->line].end = *at;
    goto done;
done:
    *end = *at;
    return result;
}
