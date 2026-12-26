#include "common.h"
#include "names/levels.h"

/* Returns whether the ladder screen's selected category (at 0x274) is 8, the clan category. */
s32 mp_ladder_screen_is_clan_category(u8 *menu) {
    return *(s32 *)(menu + 0x274) == 8;
}
