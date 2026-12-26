/* cflags: @ee296 -Os -G0 */
/* NTSC-U port of the existing OpenRAC PAL text-layout match. */
#include "common.h"
#include "names/net.h"
typedef struct {
    u16 start, end, number;
    u8 pad[6];
} Line;
typedef struct {
    u8 pad[0xB4];
    s8 *text;
    s32 text_capacity, capacity;
    u8 padC0[16];
    s32 index;
    u8 padD4[24];
    s32 number, scroll, f4, total, visible, limit, cursor_x, cursor_y, width, maxWidth, f114;
    Line *lines;
} TextArea;
/* Ends the current line of a text area at a position and starts the next one, after the space or
   newline there, scrolling once the box is full. Returns 0 when the line table is full. */
s32 text_area_tag_break_line(TextArea *layout, s32 position) {
    s32 i = layout->index;
    if (i >= layout->capacity)
        return 0;
    layout->lines[i].end = position;
    if (layout->text[position] == ' ' || layout->text[position] == '\n')
        layout->lines[i + 1].start = position + 1;
    else
        layout->lines[i + 1].start = position;
    ++layout->number;
    layout->lines[layout->index + 1].number = layout->number;
    if (layout->visible < layout->limit)
        ++layout->visible;
    else
        ++layout->scroll;
    ++layout->index;
    ++layout->total;
    layout->width = 0;
    return 1;
}
