#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 *hero_count_ptr;
void ui_overlays_forget(s32, s32);
void ranked_scoreboard_release_ui(void);

// Run `ranked_scoreboard_release_ui`, then `ui_overlays_forget` with the mask 0x200 for every active
// slot.
void ranked_scoreboard_screen_exit(void) {
    s32 i = 0;
    s32 count;
    ranked_scoreboard_release_ui();
    count = *hero_count_ptr;
    if (count > 0) {
        do {
            ui_overlays_forget(i, 0x200);
            i++;
        } while (i < *hero_count_ptr);
    }
}
