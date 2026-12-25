#include "common.h"

/* True for a class 0x2038 moby whose pvar word at +0x320 is set. */
static inline u8 is_active_class(const u8 *object)
{
    if (*(const s16 *)(object + 0xBC) == 0x2038) {
        const u8 *state = *(const u8 *const *)(object + 0xAC);
        return *(const u32 *)(state + 0x320) != 0;
    }
    return 0;
}

/* Returns false only for a class 0x2038 moby whose pvar word at +0x320 is set. */
s32 func_L01_004ED110(const u8 *moby)
{
    return !is_active_class(moby);
}
