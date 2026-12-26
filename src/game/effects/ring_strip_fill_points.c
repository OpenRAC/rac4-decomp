/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    f32 u, v;
} Spot;

extern vu0_q *D_00221270;
extern s32 *ribbon_strip_colors;
extern Spot *ribbon_strip_uvs;
extern f32 ring_point_cosines[];
extern f32 ring_point_sines[];

/* Turns v by the matrix m into a vector of the caller's and stores it. */
static __inline__ void store_turned(vu0_q *out, vu0_q *point, vu0_q v, const vu0_q *m) {
    *point = vu0_turn4(v, m);
    *out = *point;
}

/* Fills every second point of a strip, from the given one to the end, with the next corner of a ring, turned by a
   matrix, and gives it the color and the height, which is lowered by one first. */
void ring_strip_fill_points(s32 first, f32 size, f32 z, const vu0_q *m, s32 end, f32 *height, s32 color) {
    vu0_q point[1];
    vu0_q v;
    s32 i, corner;

    *height -= 1.0f;
    v = vu0_join(vu0_pair_const_q(0, 0), vu0_pair_mixed(z, 1.0f));
    for (i = first, corner = 0; i < end; i += 2, corner++) {
        v = vu0_set_xy(v, vu0_join(vu0_quad_floats(size * ring_point_cosines[corner], size * ring_point_sines[corner]),
                                   vu0_pair_const_q(0, 0)));
        store_turned(&D_00221270[i], &point[0], v, m);
        ribbon_strip_colors[i] = color;
        ribbon_strip_uvs[i].v = *height;
    }
}
