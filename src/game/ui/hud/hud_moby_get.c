#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void vif0_send_chain_once(s32 *);
extern s32 D_001170D0[];
extern s32 hud_moby_state_short[];

/* Returns the moby in HUD slot index after setting up the HUD's GS state. */
s32 hud_moby_get(s32 index) {
    vif0_send_chain_once(D_001170D0);
    return hud_moby_state_short[index];
}
