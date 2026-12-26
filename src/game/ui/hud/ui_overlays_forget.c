#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_overlay_slots_short[];

/* Clears the given bits from a context's shown and hidden overlay masks. */
void ui_overlays_forget(s32 context, s32 bits) {
    s32 *e = (s32 *)(ui_overlay_slots_short + context * 16);
    s32 mask = ~bits;
    e[2] = e[2] & mask;
    e[3] = e[3] & mask;
}
