#include "common.h"
#include "names/pal/game_data.h"

extern s32 D_0030E9DC[];
extern s32 D_001719C8[][8];
s32 save_dialog_answer_value = 0;
extern void func_004CB038(s32, s32);

/* Yes goes to dialog state 2 after copying field 19 of the selected slot's record into
   `save_dialog_answer_value`; no returns to state 1. */
void func_004CBF90(s32 arg0)
{
    if (arg0 != 0) {
        save_dialog_answer_value = D_001719C8[D_0030E9DC[0]][19];
        func_004CB038(2, 0);
    } else {
        func_004CB038(1, 0);
    }
}
