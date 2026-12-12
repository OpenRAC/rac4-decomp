/* cflags: @divpad */
#include "common.h"

s32 func_004889C0(f32 value, f32 end, f32 start)
{
    s32 result;

    if (value <= 0.0f) {
        result = 0;
        if (!(start <= 0.0f && end > 0.0f)) {
            goto done;
        }
        return 1;
    }
    result = 0;
    if (start > 0.0f) {
        if (end <= 0.0f) {
            return 1;
        }
        result = 1;
        if (!(((value - start) / (end - start)) < 0.5f)) {
            result = 0;
        }
    }
done:
    return result;
}
