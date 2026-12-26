#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void crate_spawn_embers(void *);
extern void crate_set_broken(void *, s32);
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;

/* Resets a crate to state 0 and clears its broken flag, setting it up again when the second
   argument's byte at +0x17D is 0 or 3; if the saved record lists code 9 it is marked broken at
   once. */
void crate_reset(u8 *crate, u8 *settings, u8 *record) {
    u8 *pvars;
    u8 *codes;
    s32 i;

    crate[0x20] = 0;
    pvars = *(u8 **)(crate + 0xAC);
    if (settings[0x17D] == 0 || settings[0x17D] == 3) {
        crate_spawn_embers(crate);
    }
    *(s32 *)(pvars + 0x224) = 0;
    if (record != 0 && (multiplayer_match_mode != 0 || coop_campaign_active != 1)) {
        codes = record + 0x1D;
        if (multiplayer_match_mode != 1) {
            for (i = 0; i < 6; i++) {
                if (codes[i] == 9) {
                    crate_set_broken(crate, 0);
                    i = 6;
                }
            }
        }
    }
}
