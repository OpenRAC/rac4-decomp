/* cflags: @divpad -mvu0-use-vf0-vf12 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

static __inline__ void addp(vu0_q *v, vu0_q b) { *v = vu0_add_xyz(*v, b); }
static __inline__ void subp(vu0_q *v, vu0_q b) { *v = vu0_sub_xyz(*v, b); }
static __inline__ void mulp(vu0_q *v, vu0_q b) { *v = vu0_scale_xyz(*v, b); }
static __inline__ void put(vu0_q *v, vu0_q b) { *v = b; }

/* Writes the point pairs of a ribbon strip running along a segment, alternating sweep direction per row. */
void ribbon_strip_build_flat(s32 unused, u128 start_pos, u128 width_vector, u128 length_vector, s32 n, s32 total, s32 start, s32 max, s32 *out_count, vu0_q *points) {
    vu0_q a = (vu0_q)start_pos;
    vu0_q step = (vu0_q)length_vector;
    vu0_q cross = (vu0_q)width_vector;
    vu0_q t;
    vu0_q b;
    vu0_q acc;
    vu0_q *p;
    s32 count;
    s32 i;
    s32 j;

    p = points;
    i = 0;
    count = total - start;
    mulp(&step, vu0_from_quad(vu0_float_x(1.0f / total)));
    t = step;
    mulp(&t, vu0_float_x((f32)start));
    addp(&a, t);
    b = a;
    mulp(&cross, vu0_float_x(1.0f / n));
    if (count >= max) {
        count = max;
    }
    addp(&b, step);
    *p++ = a;
    while (i < count) {
        *p = b;
        acc = vu0_zero();
        p++;
        for (j = 0; j < n; j++) {
            addp(&acc, cross);
            put(p, vu0_add_xyz(a, acc)); p++;
            put(p, vu0_add_xyz(b, acc)); p++;
        }
        i++;
        addp(&a, step);
        addp(&b, step);
        if (i >= count) {
            break;
        }
        acc = (vu0_q)width_vector;
        t = acc;
        t = vu0_add_xyz(t, b);
        *p++ = t;
        for (j = 0; j < n; j++) {
            subp(&acc, cross);
            put(p, vu0_add_xyz(a, acc)); p++;
            put(p, vu0_add_xyz(b, acc)); p++;
        }
        i++;
        addp(&a, step);
        addp(&b, step);
    }
    *out_count = p - points;
}
