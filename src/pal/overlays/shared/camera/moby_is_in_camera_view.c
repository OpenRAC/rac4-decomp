/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
extern int camera_test_sphere(vu0_q, f32, f32 *);

/* Returns 1 when `camera_test_sphere` finds the sphere of radius 96 around the position at +0x10
   visible to a camera. */
int moby_is_in_camera_view(const vu0_q *moby)
{
    vu0_q w = vu0_w_const(0x40C0);
    if (camera_test_sphere(vu0_set_w(moby[1], w), 96.0f, NULL) >= 0)
        return 1;
    return 0;
}
