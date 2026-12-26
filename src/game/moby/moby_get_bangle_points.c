/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    u8 *cls;
    u8 pad28[0x70 - 0x28];
    f32 scale;
    u8 pad74[0xC0 - 0x74];
    vu0_q rows[3];
} Moby;

extern void vector_unpack_shorts(vu0_q *, s64);

/* Writes the centre of bangle 'bangle' in world space and, when asked, its points scaled by the moby; returns the point count. */
s32 moby_get_bangle_points(Moby *moby, vu0_q *center, vu0_q *points, s32 bangle) {
    u8 *cls = moby->cls;
    s32 bangle_count = *(s16 *)(cls + 0x2E);
    u8 *table;
    u8 *entry;
    u8 *data;
    s32 point_count;
    s32 i;
    vu0_q *p;

    if (bangle_count == 0) {
        return 0;
    }
    table = cls + (bangle_count << 4);
    entry = (u8 *)(bangle + (s32)table);
    if (entry[1] == 0xFF) {
        return 0;
    }
    data = table + (entry[1] << 4);
    *center = vu0_scale(*(vu0_q *)data, vu0_float_x(moby->scale * (1.0f / 1024.0f)));
    data += 0x10;
    *center = vu0_turn(*center, moby->rows);
    *center = vu0_add_xyz(*center, moby->position);
    point_count = *(s16 *)(data + 6);
    if (points != 0 && point_count > 0) {
        p = points;
        i = point_count;
        do {
            i--;
            vector_unpack_shorts(p, *(s64 *)data);
            data += 8;
            *p = vu0_scale_f(*p, moby->scale * (1.0f / 1024.0f));
            *p = vu0_set_w(*p, vu0_unit_r());
            p++;
        } while (i);
    }
    return point_count;
}
