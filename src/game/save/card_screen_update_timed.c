#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 card_screen_step = 0, card_screen_timed_wait_frames = 0;
extern s32 memcard_screen_get_state(void), func_00159C28(s32);
extern s32 memcard_request(s32, void *, s32 (*)(void), void (*)(void));
extern void card_screen_draw_message(void), card_screen_handle_buttons(void), card_screen_close(void);
/* Card screen flow with a 30-frame wait: opens popup 1, counts down before calling
   `card_screen_handle_buttons`, then handles the card status in step 2. */
void card_screen_update_timed(void)
{
    switch (card_screen_step) {
    case 0:
        memcard_request(1, 0, 0, 0);
        card_screen_draw_message();
        card_screen_timed_wait_frames = 30;
        card_screen_step++;
        return;
    case 1: {
        s32 timer;
        card_screen_draw_message();
        timer = card_screen_timed_wait_frames;
        if (timer > 0) {
            timer--;
            card_screen_timed_wait_frames = timer;
        }
        card_screen_timed_wait_frames = timer;
        if (!timer)
            card_screen_handle_buttons();
        break;
    }
    case 2:
        if (memcard_screen_get_state() == 1 || memcard_screen_get_state() == 18)
            func_00159C28(1);
        card_screen_close();
        break;
    }
}
