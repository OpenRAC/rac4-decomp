/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
/* PAL SCES_532.85 near miss. BYTES 29/208 (18 words differ).
 * First differing words at +0x0, +0x10, +0x18, +0x1C.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_0055D0F8 nonmatching/pal/shared/func_L01_0055D0F8.c --diff
 */
#include "vu0.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Point;
typedef struct {
    s32 pad;
    Point *points;
    s32 pad8;
    s32 capacity, count, head;
    u8 pad18[24];
    vu0_q position;
} Trail;

int func_L01_0055D0F8(void *owner, Trail *t, f32 limit) {
    Point saved, root;
    vu0_q d;
    Point *p = t->points + t->head;
    f32 distance;
    int i;

    d = vu0_sub_xyz(t->position, p->q);
    d = vu0_sqrt_x(&saved.q, vu0_dot_xyz(d, d));
    root.q = d;
    distance = vec_x(d);
    if (limit <= distance)
        return 1;
    for (i = 0; i < t->count; i++) {
        distance += t->points[(t->head + t->capacity - i) % t->capacity].f[3];
        if (limit <= distance)
            return 1;
    }
    return 0;
}
