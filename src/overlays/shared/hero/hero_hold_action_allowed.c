#include "common.h"
#include "names/levels.h"

extern s32 func_L00_006F3958(void *object);

/* Returns 1 when the hero may start an action: +0x2EE0 is zero, health is above zero, the state
   is not in a fixed list, func_L00_006F3958 says no and +0x2EF4 is zero. */
s64 hero_hold_action_allowed(u8 *hero) {
    s64 result;
    s32 v;
    s32 state;

    if (*(s32 *)(hero + 0x2EE0) != 0)
        return 0;
    result = 0;
    if (!(*(f32 *)(hero + 0x2E20) <= 0.0f)) {
        state = *(s32 *)(hero + 0x25CC);
        if (state == 0x39 || state == 0x68 || state == 0x6A || state == 0x76 ||
            state == 0x7A || state == 0x7B || state == 0x7E || state == 0x7F ||
            state == 0x94)
            goto done;
        if (state == 0x99)
            goto done;
        if (func_L00_006F3958(hero) != 0)
            goto done;
        v = !*(u32 *)(hero + 0x2EF4); result = v;
    }
done:
    return result;
}
