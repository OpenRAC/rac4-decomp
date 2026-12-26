#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void trigger_set_links();
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;

// Pick the object's next state from the flags in its +0xAC block.
void trigger_init(u8 *object) {
    u8 *block = *(u8 **)(object + 0xAC);

    if (block[0x38] != 0) {
        object[0x30] = 0xFF;
    }
    if ((block[0x3D] != 0 && (multiplayer_match_mode != 0 || coop_campaign_active != 0)) ||
        (block[0x3E] != 0 && (multiplayer_match_mode != 0 || coop_campaign_active != 1))) {
        moby_set_state_level(object, 2, -1);
        return;
    }
    if (block[0x3A] != 0) {
        trigger_set_links(object, 1);
    } else if (block[0x3B] != 0) {
        trigger_set_links(object, 0);
    }
    moby_set_state_level(object, 1, -1);
}
