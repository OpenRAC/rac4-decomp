/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
extern int camera_test_sphere(vu0_q, f32, f32 *);

/* Returns 1 when a sphere of radius range around the point passes the camera view test, else 0. */
int point_is_in_camera_view(const vu0_q *pos, f32 range)
{
    vu0_q w_value = vu0_w_const(0x4080);
    if (~camera_test_sphere(vu0_set_w(*pos, w_value), range, NULL) < 0)
        return 1;
    return 0;
}
