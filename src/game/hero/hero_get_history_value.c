#include "common.h"
#include "names/game.h"

/* Returns the value pushed age entries ago from the hero's 32-entry float ring buffer, with age
   limited to the number stored. */
f32 hero_get_history_value(u8 *hero, s32 age) {
    s32 count;

    if (age >= 0x20) {
        age = 0x1F;
    }
    count = *(s32 *)(hero + 0x2C74);
    if (count < age) {
        age = count;
    }
    return *(f32 *)(hero + (((*(s32 *)(hero + 0x2C70) - age) + 0x1F) % 32 << 2) + 0x28F0);
}
