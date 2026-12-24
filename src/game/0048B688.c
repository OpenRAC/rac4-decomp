/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u16 f0;
    u8 pad2[0xA];
    s32 fC;
} Type1;

extern s32 D_00221478;
extern s32 D_0022148C;
extern s32 D_00221494;
extern s32 func_00453EF0(s32, vu0_q *, vu0_q *);
extern s32 func_00477ED0(vu0_q, s32, s32);

static __inline__ f32 square(vu0_q v) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ f32 flat_square(vu0_q v) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_mul(v, v));
    return vu0_read_x(saved[0]);
}

/* Whether a point lies in a shape: a box, a ball or a tube, of size 1 in its own axes, or an area with a border. */
s32 func_0048B688(Type1 *shape, vu0_q *point, vu0_q *local) {
    s32 tables[4] = { 0, D_00221478, D_0022148C, D_00221494 };

    if (shape->f0 < 4) {
        s32 inside = func_00453EF0(tables[shape->f0] + (shape->fC << 7), point, local);
        vu0_q place;

        if (shape->f0 == 1) {
            return inside;
        }
        if (shape->f0 == 2) {
            inside = 1;
            if (!(square(*local) < 1.0f)) {
                inside = 0;
            }
            return inside;
        }
        inside = 0;
        place = *local;
        if (fabs_asm(vec_z(place)) < 1.0f && flat_square(place) < 1.0f) {
            inside = 1;
        }
        return inside;
    }
    return func_00477ED0(*point, shape->fC, 0);
}
