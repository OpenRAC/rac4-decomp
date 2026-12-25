#include "common.h"
#include "names/game_data.h"

extern void func_0049EF30(s32);
s32 card_check_state = 1;

/* Select the active mode, resetting it when requested. */
void func_004A1D58(s32 active)
{
    if (active) {
        card_check_state = 4;
    } else {
        func_0049EF30(0);
        card_check_state = 1;
    }
}
