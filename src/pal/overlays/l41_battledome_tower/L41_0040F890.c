/* cflags: -G16 */
#include "common.h"
typedef struct { u8 pad[0x14]; u8 flag; u8 rest[3]; } Slot;
extern Slot D_L41_00375B50[][4];
f32 D_L41_00221388[4] = {0};

s32 func_L41_0040F890(s32 index)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if (D_L41_00375B50[index][i].flag)
            return 0;
    }
    if (D_L41_00221388[index] > 0.0f)
        return 0;
    return 1;
}
