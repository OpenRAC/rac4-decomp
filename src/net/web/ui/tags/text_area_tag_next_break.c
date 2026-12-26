/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct {
    u16 start;
    u16 end;
    u8 pad4[8];
} TextSpan;

typedef struct {
    u8 pad0[0xB8];
    s32 size;
    u8 padBC[0x10];
    s32 pos;
    s32 line;
    u8 padD4[0x3C];
    f32 width;
    u8 pad114[4];
    TextSpan *lines;
} Box;

extern s32 text_area_tag_range_exceeds_width(Box *box, s8 *text, s32 start, s32 end, f32 limit);
extern s32 text_area_tag_fit_range_end(Box *box, s8 *text, s32 start, s32 end, f32 limit);

/* Advances from the position (the given one, else the box's own) to the next place the text has to
   break, giving the piece's start and end. Returns 1 at a space, 2 at a newline, 3 when the piece had
   to be cut to fit, else whether anything was left. */
s32 text_area_tag_next_break(Box *box, s8 *text, s32 *start, s32 *end, s32 *pos) {
    s32 result = 1;
    s32 *at;

    if (pos != 0) {
        *start = *pos;
        at = pos;
    } else {
        *start = box->pos;
        at = &box->pos;
    }
    *end = *start;
    for (;;) {
        if (text[*at] == 0 || *at == box->size - 1) {
            if (text_area_tag_range_exceeds_width(box, text, *start, *at, box->width) != 0) {
                *at = text_area_tag_fit_range_end(box, text, *start, *at, box->width);
                result = 3;
                goto done;
            }
            result = *at != *start;
            box->lines[box->line].end = *at;
            goto done;
        } else if (text[*at] == ' ' && *at != *start) {
            if (text_area_tag_range_exceeds_width(box, text, *start, *at, box->width) != 0) {
                *at = text_area_tag_fit_range_end(box, text, *start, *at, box->width);
                result = 3;
                goto done;
            }
            box->lines[box->line].end = *at;
            goto done;
        } else if (text[*at] == '\n' || text[*at] == '\r') {
            if (text_area_tag_range_exceeds_width(box, text, *start, *at, box->width) != 0) {
                *at = text_area_tag_fit_range_end(box, text, *start, *at, box->width);
                result = 3;
                goto done;
            }
            result = 2;
            box->lines[box->line].end = *at;
            goto done;
        }
        *at = *at + 1;
    }
done:
    *end = *at;
    return result;
}
