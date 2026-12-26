/* cflags: @ee296 -Os -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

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

extern s32 text_area_tag_range_exceeds_width(TextLayout *, char *, s32, s32, f32);
extern s32 text_area_tag_fit_range_end(TextLayout *, char *, s32, s32, f32);

/* Find the next break within the measured line width. */
s32 text_area_tag_next_break(TextLayout *layout, char *text, s32 *start, s32 *end, s32 *cursor)
{
    s32 status = 1;
    s32 *at;

    if (cursor != NULL) {
        *start = *cursor;
        at = cursor;
    } else {
        *start = layout->cursor;
        at = &layout->cursor;
    }
    *end = *start;
    for (;;) {
        s32 position = *at;
        s32 next = position + 1;

        if (text[position] == 0 || position == layout->capacity - 1) {
            s32 fits = text_area_tag_range_exceeds_width(layout, text, *start, position, layout->width);
            s32 from = *start;
            s32 to = *at;

            if (fits != 0) {
                status = 3;
                *at = text_area_tag_fit_range_end(layout, text, from, to, layout->width);
                goto finish;
            }
            status = to != from;
            layout->ranges[layout->row].end = *at;
            goto finish;
        }
        if (text[position] == ' ' && position != *start) {
            if (text_area_tag_range_exceeds_width(layout, text, *start, position, layout->width) != 0) {
                status = 3;
                *at = text_area_tag_fit_range_end(layout, text, *start, *at, layout->width);
                goto finish;
            }
            layout->ranges[layout->row].end = *at;
            goto finish;
        }
        if (text[position] != '\n' && text[position] != '\r') {
            *at = next;
            continue;
        }
        if (text_area_tag_range_exceeds_width(layout, text, *start, position, layout->width) != 0) {
            status = 3;
            *at = text_area_tag_fit_range_end(layout, text, *start, *at, layout->width);
            goto finish;
        }
        status = 2;
        layout->ranges[layout->row].end = *at;
        goto finish;
    }
finish:
    *end = *at;
    return status;
}
