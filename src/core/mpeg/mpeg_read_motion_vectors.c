/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00131D30 (NTSC-U func_00131D30, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    s32 x;
    s32 y;
} MotionVector;

extern s32 mpeg_get_bits();
extern void mpeg_decode_motion_vector();

/* Reads the motion vectors of one direction: one vector copied into both slots, or two field
   vectors each preceded by a field select bit. */
void mpeg_read_motion_vectors(void *decoder, MotionVector *mv, s32 dmvector, s32 *field_selects, s32 direction, s32 vector_count, s32 field_format, s32 x_r_size, s32 y_r_size, s32 arg0, s32 arg1)
{
    if (vector_count == 1) {
        if (field_format == 0 && arg0 == 0) {
            s32 v = mpeg_get_bits(decoder, 1);
            field_selects[direction] = v;
            field_selects[direction + 2] = v;
        }
        mpeg_decode_motion_vector(decoder, &mv[direction], dmvector, x_r_size, y_r_size, arg0, arg1, 0);
        mv[direction + 2].x = mv[direction].x;
        mv[direction + 2].y = mv[direction].y;
    } else {
        field_selects[direction] = mpeg_get_bits(decoder, 1);
        mpeg_decode_motion_vector(decoder, &mv[direction], dmvector, x_r_size, y_r_size, arg0, arg1, 0);
        field_selects[direction + 2] = mpeg_get_bits(decoder, 1);
        mpeg_decode_motion_vector(decoder, &mv[direction + 2], dmvector, x_r_size, y_r_size, arg0, arg1, 0);
    }
}
