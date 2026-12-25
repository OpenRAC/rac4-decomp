#include "common.h"
#include "names/pal/level_01.h"

extern u32 moby_array_end;
extern s32 func_L01_006B9368(void *src);
extern u8 *func_00489750(void *src);

/* PAL: from rac3-decomp's func_L39_0066C828 */
s32 func_L01_006B9310(void *src) {
    if ((u32)src < moby_array_end) {
        return func_L01_006B9368(src);
    }
    return (*(s32 (**)(void *))(func_00489750(src) + 4))(src);
}
