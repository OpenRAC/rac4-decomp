#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 meter_overlay_state_short[];
void ui_overlays_forget(s32, s32);

// Clear bit index of the mask at `meter_overlay_state_short`. When no bit is left set the state
// word at +4 to 4 or 3 depending on the +0x25 byte, otherwise run `ui_overlays_forget`
// with 0x400 for that index.
void meter_overlay_close(s32 index) {
    s32 value = *(s32 *)meter_overlay_state_short & ~(1 << index);
    *(s32 *)meter_overlay_state_short = value;
    if (value == 0) {
        if (meter_overlay_state_short[0x25] != 0) *(s32 *)(meter_overlay_state_short + 4) = 4;
        else *(s32 *)(meter_overlay_state_short + 4) = 3;
    } else {
        ui_overlays_forget(index, 0x400);
    }
}
