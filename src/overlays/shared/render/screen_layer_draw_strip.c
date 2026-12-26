/* cflags: @divpad */
#include "common.h"
#include "names/levels.h"

typedef struct {
    f32 x, y, z, w;
} Point;

/* Writes a textured strip between two interpolated edges into the packet, one pair of vertices for each slice. */
void screen_layer_draw_strip(u64 **packet, s32 x, s32 color0, s32 end, s32 color1, f32 *corners) {
    Point a;
    Point da;
    Point b;
    Point db;
    s32 count;
    s32 step;
    f32 part;
    s32 i;
    s32 pos;

    end -= x;
    count = end >> 9;
    step = end / count;
    a.x = corners[0];
    a.y = corners[1];
    part = 1.0f / count;
    da.x = (corners[2] - corners[0]) * part;
    da.y = (corners[3] - corners[1]) * part;
    b.x = corners[4];
    b.y = corners[5];
    db.x = (corners[6] - corners[4]) * part;
    db.y = (corners[7] - corners[5]) * part;
    *(*packet)++ = ((count + 1) * 2 | 0x8000) | ((u64)0x9000 << 46);
    *(*packet)++ = 0x5353;
    pos = x;
    for (i = 0; i <= count; i++) {
        s32 px;
        s32 py;

        px = a.x;
        py = a.y;
        *(*packet)++ = ((u64)py << 16) | px;
        *(*packet)++ = pos | ((u64)color0 << 16);
        px = b.x;
        py = b.y;
        *(*packet)++ = ((u64)py << 16) | px;
        *(*packet)++ = pos | ((u64)color1 << 16);
        pos += step;
        a.x += da.x;
        a.y += da.y;
        b.x += db.x;
        b.y += db.y;
    }
}
