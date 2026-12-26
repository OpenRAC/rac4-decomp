/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0xC0];
    vu0_q basis[4];
} Moby;

extern s32 draw_camera;
void ribbon_group_set_point_position(s32, u8 *, s32, vu0_q *);

/* Hands on a point and, when there is an object, stores the object and the point in the object's own axes. */
void ribbon_moby_store_end_point(u8 *arg0, Moby *moby, vu0_q *point, s32 arg3, vu0_q *out, vu0_q *local, Moby **owner) {
    if (moby != 0) {
        vu0_q inverse[3];

        *owner = moby;
        *local = vu0_sub_xyz(*point, vu0_scale_xyz(*(vu0_q *)moby, vu0_const_x(0x3A800000)));
        vu0_transpose3(inverse, moby->basis);
        *local = vu0_turn(*local, inverse);
    } else {
        *owner = 0;
        *local = 0;
    }
    *out = *point;
    ribbon_group_set_point_position((s32)&draw_camera, arg0, arg3, out);
}
