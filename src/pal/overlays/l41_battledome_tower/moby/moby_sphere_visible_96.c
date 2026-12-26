/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
extern int camera_test_sphere(vu0_q, f32, f32 *);

/* Returns 1 when a sphere at the moby position with radius 96 passes the camera sphere test. */
int moby_sphere_visible_96(const vu0_q *moby_data)
{
    vu0_q w = vu0_w_const(0x40C0);
    if (camera_test_sphere(vu0_set_w(moby_data[1], w), 96.0f, NULL) >= 0)
        return 1;
    return 0;
}
