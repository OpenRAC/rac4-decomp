#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct OverlayState {
    u8 dirty;
    u8 unknown1[7];
    s32 shown;
    s32 hidden;
} OverlayState;
typedef struct OverlayEntry {
    u32 tag;
    void (*show)(s32 context);
    void (*hide)(s32 context);
} OverlayEntry;
extern OverlayState ui_overlay_slots[];
extern OverlayEntry ui_overlay_handlers[];

/* When a context is marked, runs the hide handler of every shown overlay not yet hidden. */
void ui_overlays_hide_shown(s32 context)
{
    OverlayState *state = (OverlayState *)((u32)ui_overlay_slots + (u32)context * sizeof(OverlayState));
    if (state->dirty) {
        s32 i = 0;
        OverlayEntry *entry = ui_overlay_handlers;
        state->dirty = 0;
        do {
            if (((state->shown >> i) & 1) && (((state->hidden >> i) ^ 1) & 1)) {
                if (entry->hide) {
                    entry->hide(context);
                }
            }
            i++;
            entry++;
        } while (i < 11);
        state->hidden = state->shown;
    }
}
