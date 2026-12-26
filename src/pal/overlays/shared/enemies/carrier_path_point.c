/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct Path {
    s32 count;
    u8 pad4[0xC];
    vu0_q points[1];
} Path;

typedef struct State {
    u8 pad0[0xDA0];
    vu0_q before;
    vu0_q after;
    vu0_q last;
} State;

/* The quadword at a byte offset from the path. The offset is a parameter of its own because the disc computes the address of
 * two neighbouring points twice (addu, then daddu at 0x2C); with p->points[i] GCC computes it once and the function is 4 bytes
 * shorter. */
static __inline__ vu0_q path_quad(Path *path, s32 offset) {
    return *(vu0_q *)((u8 *)path + offset);
}

#define POINT(i) ((i) * 16 + 0x10) /* offset of points[i] */

// Writes the point t of the way from path point i to point i + 1. Past the
// ends of the path the points come from the state: before for a negative i,
// after behind the last point, then last.
void carrier_path_point(State *state, Path *path, s32 segment, vu0_q *out, f32 t) {
    vu0_q from, to;

    if (segment >= path->count) {
        from = state->after;
        to = state->last;
    } else if (segment == path->count - 2) {
        from = path_quad(path, POINT(segment));
        to = path_quad(path, POINT(segment + 1));
    } else if (segment == path->count - 1) {
        from = path_quad(path, POINT(segment));
        to = state->after;
    } else {
        if (segment < 0)
            from = state->before;
        else
            from = path_quad(path, POINT(segment));
        to = path_quad(path, POINT(segment + 1));
    }
    *out = vu0_lerp_xyz(from, to, vu0_float_x(t));
}
