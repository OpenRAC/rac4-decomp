#include "common.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 D_0030E9DC[];
extern s32 memcard_state[][8];
s32 save_dialog_answer_value = 0;
extern void func_004CA1D0(s32, s32);

/* Yes goes to dialog state 2 after copying field 19 of the selected slot's record into
   `save_dialog_answer_value`; no returns to state 1. */
void func_004CB0F0(s32 arg0)
{
    if (arg0 != 0) {
        save_dialog_answer_value = memcard_state[D_0030E9DC[0]][19];
        func_004CA1D0(2, 0);
    } else {
        func_004CA1D0(1, 0);
    }
}
