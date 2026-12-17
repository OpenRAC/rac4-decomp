/* cflags: @ee296 -Os -G0 */
/* NTSC-U port of the existing OpenRAC PAL text-layout match. */
#include "common.h"
typedef struct {
    u16 start, end, number;
    u8 pad[6];
} Line;
typedef struct {
    u8 pad[0xB4];
    s8 *text;
    s32 b8, capacity;
    u8 padC0[16];
    s32 index;
    u8 padD4[24];
    s32 number, scroll, f4, total, visible, limit, f104, f108, width, maxWidth, f114;
    Line *lines;
} Layout;
s32 func_01EFA964(Layout *p, s32 pos) {
    s32 i = p->index;
    if (i >= p->capacity)
        return 0;
    p->lines[i].end = pos;
    if (p->text[pos] == ' ' || p->text[pos] == '\n')
        p->lines[i + 1].start = pos + 1;
    else
        p->lines[i + 1].start = pos;
    ++p->number;
    p->lines[p->index + 1].number = p->number;
    if (p->visible < p->limit)
        ++p->visible;
    else
        ++p->scroll;
    ++p->index;
    ++p->total;
    p->width = 0;
    return 1;
}
