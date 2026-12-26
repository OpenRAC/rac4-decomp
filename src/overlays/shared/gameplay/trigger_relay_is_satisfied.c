#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 moby_switch_is_satisfied(void *arg0);
extern u8 *moby_array_short;

/* Returns 1 when the done flag is set, or when at least one of the four linked entries is used
   and every used moby passes its class check; else 0. */
s32 trigger_relay_is_satisfied(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0xAC);
    s32 result = 0;
    s32 *p;
    s32 i;
    s32 index;
    s32 passed;

    if (*(s32 *)(pvars + 0x48) != 0) {
        return 1;
    }
    i = 0;
    {
        s32 neg = -1;
        s32 one = 1;
        p = (s32 *)(pvars + 0x30);
        for (; i < 2; i++) {
            index = *p;
            result = (index != -1) ? one : result;
            passed = (index == neg) || (moby_switch_is_satisfied(moby_array_short + (index << 8)) != 0);
            if ((u8)passed == 0) {
                return 0;
            }
            p++;
        }
    }
    i = 0;
    p = (s32 *)(pvars + 0x38);
    for (; i < 2; i++) {
        index = *p;
        result = (index != -1) ? 1 : result;
        passed = (index == -1) || (moby_switch_is_satisfied(moby_array_short + (index << 8)) != 0);
        if ((u8)passed == 0) {
            return 0;
        }
        p++;
    }
    return result;
}
