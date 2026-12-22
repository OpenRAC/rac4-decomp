/* cflags: @divpad -G16 */
#include "common.h"
#include "vu0.h"

f32 D_0021E9F0[4] = { 1.4f, 1.35f, 1.23f, 0.9f };
extern f32 *D_L00_00221278;

/* Write two texture coordinates per row, mirrored about the middle of the strip. */
s32 func_00435360(void *object, f32 u, f32 v, f32 uScale, f32 vScale)
{
    s32 row, side;
    s32 rows = 7;
    s32 middle = rows / 2;

    (void)object;
    for (row = 0; row < rows; row++) {
        f32 halfWidth = D_0021E9F0[abs_asm(middle - row)] / D_0021E9F0[0] * 0.5f;
        for (side = 0; side < 2; side++) {
            f32 sign = (side & 1) ? 1.0f : -1.0f;
            D_L00_00221278[row * 4 + side * 2] = (halfWidth * sign + 0.5f + u) * uScale;
            D_L00_00221278[row * 4 + side * 2 + 1] = (row * (1.0f / (f32)(rows - 1)) + v) * vScale;
        }
    }
    return rows * 2;
}
