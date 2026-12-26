#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 hero_vehicle_is_wrecked(void *object);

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
        if (hero_vehicle_is_wrecked(hero) != 0)
            goto done;
        v = !*(u32 *)(hero + 0x2EF4); result = v;
    }
done:
    return result;
}
