#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void func_0046A320(void);
extern void ui_player_apply_pending_mode(s32);
extern void results_screen_release_images(void);
extern void results_screen_release_ui(void);
extern s32 *hero_count_ptr;

// Run the three setup calls, then `ui_player_apply_pending_mode` for every active slot.
void results_screen_exit(void) {
    s32 i = 0;
    results_screen_release_ui();
    results_screen_release_images();
    func_0046A320();
    if (*hero_count_ptr > 0) {
        do {
            ui_player_apply_pending_mode(i);
            i++;
        } while (i < *hero_count_ptr);
    }
}
