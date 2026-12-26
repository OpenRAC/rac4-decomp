/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 D_0021E788[];
extern s32 D_0021E78C;
extern u32 weapon_is_owned(void *, s32);

/* Returns a value derived from the hero's flags: the value at +0x2F8, replaced by 2 or 1 under
   two global flags and by 1 in some states, then cleared to 0 when byte +0x438 is set and +0x437
   is not. The caller stores it at +0x2659. */
s32 hero_get_gravity_mode(u8 *hero) {
    s32 result = *(s16 *)(hero + 0x2F8);
    s32 state;
    if (D_0021E788[0] != 0) {
        if (D_0021E78C == 0) result = 2;
    }
    if (D_0021E78C != 0) {
        result = 1;
    } else {
        state = *(s32 *)(hero + 0x25CC);
        if (state == 0x3B || (state == 0x70 && hero[0x438] == 0) || state == 0x6F
            || *(s16 *)(hero + 0x3D6) != 0
            || (hero[0x437] != 0 && weapon_is_owned(*(void **)(hero + 0x26E4), 0x12) != 0
                && *(s32 *)(hero + 0x25CC) == 0 && *(s16 *)(hero + 0x2FE) < 3)) {
            result = 1;
        }
    }
    if (result == 1) {
        if (hero[0x438] != 0) {
            if (hero[0x437] == 0) result = 0;
        }
    }
    return result;
}
