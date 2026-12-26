#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
s32 card_screen_step = 0, card_screen_checked_wait_frames = 0;
extern s32 memcard_queue_common_load(void);
extern s32 memcard_request(s32, void *, s32 (*)(void), void (*)(void));
extern void card_screen_draw_message(void), card_screen_handle_buttons(void), card_screen_close(void);
/* Card screen flow like `card_screen_update_timed` that opens popup 3 with a check callback, waits 30 frames,
   then runs `card_screen_close`. */
void card_screen_update_checked(void)
{
    switch (card_screen_step) {
    case 0:
        memcard_request(3, 0, memcard_queue_common_load, 0);
        card_screen_draw_message();
        card_screen_checked_wait_frames = 30;
        card_screen_step++;
        break;
    case 1:
        card_screen_draw_message();
        {
            s32 count = card_screen_checked_wait_frames;
            if (count > 0) {
                count--;
                card_screen_checked_wait_frames = count;
            }
            card_screen_checked_wait_frames = count;
        }
        if (!card_screen_checked_wait_frames)
            card_screen_handle_buttons();
        break;
    case 2:
        card_screen_close();
        break;
    }
}
