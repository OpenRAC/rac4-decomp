#include "common.h"

extern s32 func_L01_003D0668(const u8 *object);

/* Returns 1 when the trigger has played at least once and either does not need its slots idle or
   none of them is active. */
s32 func_L01_003D0B20(const u8 *object)
{
    const u8 *state = *(const u8 *const *)(object + 0xAC);
    s32 result = 0;
    if (state[0x96] != 0) {
        if (state[0x95] == 0 || func_L01_003D0668(object) == 0)
            result = 1;
    }
    return result;
}
