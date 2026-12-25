/* Not matching yet: SIZE ours 444 / disc 452 (tools/try_func.py func_L00_00688FE8 --diff). Not part of the build. */
/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division @divpad */
#include "common.h"

typedef struct {
    f32 x, y, z, w;
} Point;

/* Writes a textured strip between two interpolated edges into the packet, one pair of vertices for each slice. */
void func_L00_00688FE8(u64 **packet, s32 x, s32 color0, s32 end, s32 color1, f32 *corners)
{
    Point a;
    Point da;
    Point b;
    Point db;
    s32 count;
    s32 step;
    f32 part;
    s32 i;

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
    *(*packet)++ = ((count + 1) * 2 | 0x8000) | ((u64)0x9000 << 14);
    *(*packet)++ = 0x5353;
    for (i = 0; i <= count; i++) {
        *(*packet)++ = ((u64)(s32)a.y << 16) | (s32)a.x;
        *(*packet)++ = x | ((u64)color0 << 16);
        *(*packet)++ = ((u64)(s32)b.y << 16) | (s32)b.x;
        *(*packet)++ = x | ((u64)color1 << 16);
        x += step;
        a.x += da.x;
        a.y += da.y;
        b.x += db.x;
        b.y += db.y;
    }
}
