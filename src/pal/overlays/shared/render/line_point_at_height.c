/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/levels.h"

// Writes the point of the line through pos along dir whose z is z (x, y and z; w is dir's).
void line_point_at_height(vu0_q *out, vu0_q *pos, vu0_q *dir, f32 z)
{
    vu0_q origin = *pos;
    vu0_q direction = *dir;
    vu0_q scale;
    vu0_q step;
    vu0_q point;
    f32 s = (z - vec_z(origin)) / vec_z(direction);

    /* qmtc2 takes a 64-bit GPR: widen the bits of s to 64 bits. */
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"((s64)*(s32 *)&s));
    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(step) : "0"(direction), "j"(scale));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(point) : "0"(step), "j"(origin));
    *out = point;
}
