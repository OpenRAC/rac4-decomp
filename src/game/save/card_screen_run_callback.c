#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void func_0047F768(s32 arg0, s32 arg1);
extern void func_004D3EF0(void);
extern void (*D_002219EC)(void);

s32 card_screen_step = 0;

/* Steps the card screen: first runs and clears a pending callback, then moves on until it calls
   func_004D3EF0 each frame. */
void card_screen_run_callback(void) {
    s32 v1 = card_screen_step;

    switch (v1) {
    case 0:
        if (D_002219EC != 0) {
            D_002219EC();
            D_002219EC = 0;
        }
        func_0047F768(0, 0);
        v1 = card_screen_step;
        v1 = v1 + 1;
        card_screen_step = v1;
        break;
    case 1:
        card_screen_step = 2;
        break;
    case 2:
        func_004D3EF0();
        break;
    }
}
