/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
extern int camera_test_sphere(vu0_q, f32, f32 *);

/* Returns 1 if `camera_test_sphere` accepts the point at moby_rows[1] with radius 6 within distance 96,
   probably an on-screen visibility test. */
int homing_device_is_visible(const vu0_q *moby_rows)
{
    vu0_q w = vu0_w_const(0x40C0);
    if (camera_test_sphere(vu0_set_w(moby_rows[1], w), 96.0f, NULL) >= 0)
        return 1;
    return 0;
}
