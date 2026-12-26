/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"

extern s32 D_00222010[2];
extern vu0_q vector_from_angles(void *, f32, f32, f32);

// Stores `vector_from_angles`(D_00222010, x, y, z) offset by offset (xyz) in out; w is the callee's.
void vector_from_angles_offset(vu0_q *out, vu0_q offset, f32 x, f32 y, f32 z)
{
    vu0_q pos;
    __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(vector_from_angles(D_00222010, x, y, z)), "j"(offset));
    *out = pos;
}
