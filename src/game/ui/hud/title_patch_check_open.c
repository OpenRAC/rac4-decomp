#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

// Calls the two helpers, clears the two counters and the word at 0x10, and re-arms the timer at 0x1CC once it has run out.
extern void *title_patch_check_screen_get(void);
extern void gui_id_base_reset(s32 *arg0);
extern s32 gui_queue_screen(s32 arg0);
extern u8 memcard_state[];

s32 title_card_dialog_step = 0;
s32 title_card_dialog_frames = 0;

/* Opens the screen from `title_patch_check_screen_get`, resets two counters and re-queues a memory card request
   when none is pending. */
void title_patch_check_open(void) {
    u8 *card;

    gui_id_base_reset(title_patch_check_screen_get());
    gui_queue_screen((s32)title_patch_check_screen_get());
    title_card_dialog_step = 0;
    title_card_dialog_frames = 0;
    card = memcard_state;
    *(s32 *)(card + 0x10) = 0;
    if (*(s32 *)(card + 0x1CC) < 0) {
        *(s32 *)(card + 0x1D0) = 0;
        *(s32 *)(card + 0x1CC) = 7;
    }
}
