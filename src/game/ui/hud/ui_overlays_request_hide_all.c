#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_overlay_slots_short[];

// Set the byte at offset 1 of the 16-byte record at index arg0 to 1.
void ui_overlays_request_hide_all(s32 arg0) {
    u8 *p = ui_overlay_slots_short + (arg0 << 4);
    p[1] = 1;
}
