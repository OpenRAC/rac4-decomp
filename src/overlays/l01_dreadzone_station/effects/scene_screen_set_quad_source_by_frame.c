#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 D_0023F674[];
extern u8 scene_screen_frame_quad_source[];
extern vu0_q D_003B40F0[];
extern s32 D_0022FEA4[];
extern vu0_q scene_screen_first_start_point[1];
extern vu0_q scene_screen_second_start_point[1];
extern vu0_q scene_screen_third_start_point[1];
vu0_q *scene_screen_first_start_point_ptr = scene_screen_first_start_point;
vu0_q *scene_screen_second_start_point_ptr = scene_screen_second_start_point;
vu0_q *scene_screen_third_start_point_ptr = scene_screen_third_start_point;

/* Copies the start point that belongs to the current step into the table entry, then selects and returns that table.
 * The one-pass loop keeps the address of the entry in front of the load, as on the disc. */
s32 scene_screen_set_quad_source_by_frame(void)
{
    s32 step = D_0023F674[0];
    vu0_q *from;
    vu0_q *to;
    vu0_q start;

    if (step >= 0x834) {
        from = scene_screen_third_start_point_ptr;
    } else {
        from = scene_screen_first_start_point_ptr;
        if (step >= 0x60E) {
            from = scene_screen_second_start_point_ptr;
            /* FAKEMATCH: a dead store. jump.c turns an arm of one single load into a movz; the disc has the branch. */
            step = 0;
        }
    }
    to = D_003B40F0;
    do {
        start = *from;
    } while (0);
    *to = start;
    return D_0022FEA4[0] = (s32)scene_screen_frame_quad_source;
}
