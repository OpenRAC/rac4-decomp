/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *quad_corners_l01;

/* Writes the two corners of one trail cross-section, the center plus and minus the side vector,
   into the vertex buffer. */
void trail_write_corners(s32 arg0, s32 vertex_index, vu0_q center, vu0_q side) {
    *(vu0_q *)(((u8 *)((vu0_q *)(quad_corners_l01) + vertex_index))) = vu0_add_xyz(center, side);
    *(vu0_q *)(((u8 *)((vu0_q *)(quad_corners_l01) + vertex_index)) + 0x10) = vu0_sub_xyz(center, side);
}
