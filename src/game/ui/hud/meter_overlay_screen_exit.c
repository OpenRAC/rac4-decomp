#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 *hero_count_ptr;
void ui_overlays_forget(s32, s32);
void meter_overlay_release(void);

// Run `meter_overlay_release`, then `ui_overlays_forget` with the mask 0x400 for every active
// slot.
void meter_overlay_screen_exit(void) {
    s32 i = 0;
    s32 count;
    meter_overlay_release();
    count = *hero_count_ptr;
    if (count > 0) {
        do {
            ui_overlays_forget(i, 0x400);
            i++;
        } while (i < *hero_count_ptr);
    }
}
