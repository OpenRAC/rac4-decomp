#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u32 pad00;
    u32 requested;
    u8 pad08[8];
} OverlayRequest;

extern OverlayRequest ui_overlay_slots[];

/* Sets or clears bits of a context's requested overlay mask. */
void ui_overlays_request(s32 context, u32 mask, s32 enable)
{
    OverlayRequest *slot = &ui_overlay_slots[context];
    if (enable) {
        slot->requested |= mask;
    } else {
        slot->requested &= ~mask;
    }
}
