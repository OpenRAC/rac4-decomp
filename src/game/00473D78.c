/* cflags: @divpad */
#include "common.h"
#include "vu0.h"

/* n = (s32)(delta.z / step); store n in *count if non-null; return start.z + delta.z * n - ((n * n + n) >> 1) * step. */
f32 func_00473D78(vu0_q start, vu0_q delta, s32 *count, f32 step)
{
    f32 d;
    s32 n;
    f32 result;

    d = vec_z(delta);
    n = d / step;
    result = vec_z(start) + d * (f32)n - (f32)((n * n + n) >> 1) * step;
    if (count != NULL) {
        *count = n;
    }
    return result;
}
