#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 card_screen_step = 0, D_0021FB8C = 0;
extern s32 memcard_screen_get_state(void), func_00159C28(s32);
extern s32 func_00465C10(s32, void *, s32 (*)(void), void (*)(void));
extern void func_004D3EF8(void), func_004D4328(void), func_004D3EF0(void);
/* Card screen flow with a 30-frame wait: opens popup 1, counts down before calling
   func_004D4328, then handles the card status in step 2. */
void func_004D3B78(void)
{
    switch (card_screen_step) {
    case 0:
        func_00465C10(1, 0, 0, 0);
        func_004D3EF8();
        D_0021FB8C = 30;
        card_screen_step++;
        return;
    case 1: {
        s32 timer;
        func_004D3EF8();
        timer = D_0021FB8C;
        if (timer > 0) {
            timer--;
            D_0021FB8C = timer;
        }
        D_0021FB8C = timer;
        if (!timer)
            func_004D4328();
        break;
    }
    case 2:
        if (memcard_screen_get_state() == 1 || memcard_screen_get_state() == 18)
            func_00159C28(1);
        func_004D3EF0();
        break;
    }
}
