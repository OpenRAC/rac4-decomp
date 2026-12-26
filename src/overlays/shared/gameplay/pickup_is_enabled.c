/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"
#define M2C_FIELD(base, kind, offset) (*(kind)((u8 *)(base) + (offset)))

extern void *match_rules;

/* Returns 1 when the pickup has no mode mask (+0xFC) or the mask shares a bit with the game
   settings byte at +0x14. */
s32 pickup_is_enabled(void *pickup) {
    s32 mode_mask;
    s32 enabled;

    mode_mask = M2C_FIELD(M2C_FIELD(pickup, void **, 0xAC), s32 *, 0xFC);
    enabled = 0;
    if ((mode_mask == 0) || (mode_mask & M2C_FIELD(match_rules, s8 *, 0x14))) {
        enabled = 1;
    }
    return enabled;
}
