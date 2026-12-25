/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 u, v;
} Spot;

extern vu0_q *D_00221270;
extern s32 *D_00221274;
extern Spot *D_00221278;
extern f32 D_003D0340[];
extern f32 D_003D0370[];

/* Turns v by the matrix m into a vector of the caller's and stores it. */
static __inline__ void store_turned(vu0_q *out, vu0_q *point, vu0_q v, const vu0_q *m) {
    *point = vu0_turn4(v, m);
    *out = *point;
}

/* Fills every second point of a strip, from the given one to the end, with the next corner of a ring, turned by a
   matrix, and gives it the color and the height, which is lowered by one first. */
void func_00450EB0(s32 first, f32 size, f32 z, const vu0_q *m, s32 end, f32 *height, s32 color) {
    vu0_q point[1];
    vu0_q v;
    s32 i, corner;

    *height -= 1.0f;
    v = vu0_join(vu0_pair_const_q(0, 0), vu0_pair_mixed(z, 1.0f));
    for (i = first, corner = 0; i < end; i += 2, corner++) {
        v = vu0_set_xy(v, vu0_join(vu0_quad_floats(size * D_003D0340[corner], size * D_003D0370[corner]),
                                   vu0_pair_const_q(0, 0)));
        store_turned(&D_00221270[i], &point[0], v, m);
        D_00221274[i] = color;
        D_00221278[i].v = *height;
    }
}
