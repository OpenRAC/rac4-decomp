#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 func_L00_0059FB08(u128 arg0, f32 arg1);

/* Returns 1 when func_L00_0059FB08 finds a collision shape holding the point with no margin. */
s32 point_is_inside_shape(u128 *position) {
    return func_L00_0059FB08(*position, 0.0f) != 0;
}
