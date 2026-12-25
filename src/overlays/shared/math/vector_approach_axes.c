#include "common.h"
#include "names/levels.h"

f32 func_L00_0059B748(void *, f32, f32, f32, f32, f32);

/* Run each component of a vector toward a target through the per-axis filter. */
void vector_approach_axes(void *moby, f32 *value, f32 *target, f32 a, f32 b, f32 c) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x70);
    f32 x = func_L00_0059B748(pvars + 0x120, value[0], target[0], a, b, c);
    f32 y = func_L00_0059B748(pvars + 0x124, value[1], target[1], a, b, c);
    f32 z = func_L00_0059B748(pvars + 0x128, value[2], target[2], a, b, c);
    value[0] = x;
    value[1] = y;
    value[2] = z;
}
