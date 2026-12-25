#include "common.h"
#include "names/game_data.h"

extern void func_00465C10(s32, s32, void *, s32);
extern void func_0047F568(s32, s32, s32, s32, s32);
extern void func_004D3EF0(void);
extern void func_00469118(void);

s32 card_screen_step = 0;

/* Dispatch on the `card_screen_step` state counter: state 0 sets up, state 1 ticks the counter, state 2 clears the flag */
void func_004D3A48(void) {
    s32 state = card_screen_step;
    switch (state) {
    case 0:
        func_00465C10(1, 0, func_00469118, 0);
        /* fall through */
    case 1:
        func_0047F568(4, 1, 1, 0, 0);
        state = card_screen_step;
        state = state + 1;
        card_screen_step = state;
        break;
    case 2:
        func_004D3EF0();
        break;
    }
}
