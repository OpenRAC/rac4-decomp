#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
s32 card_screen_step = 0;
extern u8 D_002213E0;
extern s32 memcard_request(s32, void *, s32 (*)(void), void (*)(void));
extern s32 game_state_request(s32, s32, s32, s32, u8 *);
extern void card_screen_close(void);
/* Card screen flow: step 0 opens popup 6 and sets a flag, step 1 calls `game_state_request`, step 2
   runs `card_screen_close`. */
void card_screen_update_load(void)
{
    switch (card_screen_step) {
    case 0:
        memcard_request(6, 0, 0, 0);
        D_002213E0 = 1;
    case 1:
        game_state_request(4, 1, 1, 0, 0);
        card_screen_step++;
        break;
    case 2:
        card_screen_close();
        break;
    }
}
