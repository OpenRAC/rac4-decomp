/* cflags: -fno-opt-stack @divpad */
#include "common.h"

extern void func_0014A230(f32 *values, s32 count, f32 a, f32 b);

/* Sets scale = 2.0f / count and calls func_0014A230(values, count, scale * 0.54f, scale * 0.46f). */
void func_0014A1D8(f32 *values, s32 count)
{
    f32 scale = 2.0f / (f32)count;

    func_0014A230(values, count, scale * 0.54f, scale * 0.46f);
}
