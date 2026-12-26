/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern void ui_overlays_request(s32 index, u32 mask, s32 enable);

/* Sets or clears bits in a player's requested overlay mask through `ui_overlays_request`. */
void ui_overlays_request_forward(s32 player, u32 mask, s32 enable) {
    ui_overlays_request(player, mask, enable);
}
