#include "common.h"
#include "names/levels.h"

/* Returns the weapon number that goes with `source`, judged by its class; for any other class it
   is the bot's own weapon. Returns 0 without a source. */
s32 squad_bot_get_weapon_for_source(const u8 *moby, const u8 *source)
{
    const u8 *vars = *(const u8 *const *)(moby + 0xAC);
    s16 class_id;

    if (source == NULL) {
        return 0;
    }
    class_id = *(const s16 *)(source + 0xBC);
    if (class_id == 0x1B35) {
        return vars[0x674] == 7 ? 7 : 2;
    }
    if (class_id == 0x20D6) {
        return 6;
    }
    if (class_id == 0x268B) {
        return 1;
    }
    if (class_id == 0x260D) {
        return 5;
    }
    return vars[0x674];
}
