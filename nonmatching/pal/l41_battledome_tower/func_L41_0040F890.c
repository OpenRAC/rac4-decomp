/* cflags: -G16 */
/* Not matching yet. SIZE ours 108 / disc 112.
 * Reproduce with
 * python tools/check_func.py --version pal func_L41_0040F890 nonmatching/pal/l41_battledome_tower/func_L41_0040F890.c --diff
 */
#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; } Type1;
extern Type1 D_00375B50[][4];
f32 D_L41_00221388[4] = {0};

s32 func_L41_0040F890(s32 index)
{
    u8 *flag = (u8 *)&D_00375B50[index][0].f14;
    s32 i = 0;
    s32 result = 0;
    do {
        if (*flag != 0)
            return 0;
        i++;
        flag += sizeof(Type1);
    } while (i < 4);
    if (!(0.0f < D_L41_00221388[index]))
        result = 1;
    return result;
}
