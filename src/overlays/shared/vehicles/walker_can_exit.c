#include "common.h"
#include "names/levels.h"

/* True for a class 0x2038 moby whose pvar word at +0x320 is set. */
static inline u8 is_active_class(const u8 *object)
{
    if (*(const s16 *)(object + 0xBC) == 0x2038) {
        const u8 *state = *(const u8 *const *)(object + 0xAC);
        return *(const u32 *)(state + 0x320) != 0;
    }
    return 0;
}

/* Returns false for a class 0x2038 moby with the +0x320 word set, when the byte at +0x355 is
   set, or when its legs moby is in state 3; true otherwise. */
s32 walker_can_exit(const u8 *moby)
{
    const u8 *vars;
    const u8 *legs;
    if (is_active_class(moby))
        return 0;
    vars = *(const u8 *const *)(moby + 0xAC);
    if (vars[0x355] != 0)
        return 0;
    legs = *(const u8 *const *)(vars + 0x2F4);
    if (legs != NULL && legs[0x20] == 3)
        return 0;
    return 1;
}
