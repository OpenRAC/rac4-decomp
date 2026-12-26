/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xDA0];
    vu0_q before;
    vu0_q end;
    vu0_q after;
} Owner;

/* One point of a path. */
static __inline__ vu0_q point_at(const vu0_q *point) {
    return *point;
}

/* The point t of the way along segment i of a path; the owner's own points stand in beyond its ends.
   The first quadword of the path holds the number of points. */
void carrier_path_point(Owner *owner, vu0_q *path, s32 segment, vu0_q *out, f32 t) {
    vu0_q a, b;
    s32 count = *(s32 *)path;

    if (segment >= count) {
        a = owner->end;
        b = owner->after;
    } else if (segment == count - 2) {
        a = point_at(&path[segment + 1]);
        b = point_at(&path[segment + 2]);
    } else if (segment == count - 1) {
        b = owner->end;
        a = point_at(&path[segment + 1]);
    } else {
        if (segment < 0) {
            a = owner->before;
        } else {
            a = point_at(&path[segment + 1]);
        }
        b = point_at(&path[segment + 2]);
    }
    *out = vu0_lerp_xyz(a, b, vu0_float_x(t));
}
