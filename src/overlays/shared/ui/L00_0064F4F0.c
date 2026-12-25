#include "common.h"
#include "names/game.h"

void func_00497980();                                 /* extern */
void challenge_menu_start_selected();                                  /* extern */

/* Answers a challenge prompt: with a nonzero argument probably plays menu sound 0xE and starts
   the selected challenge, otherwise plays sound 0xC. */
void func_L00_0064F4F0(s32 confirmed) {
    if (confirmed != 0) {
        func_00497980(0xE);
        challenge_menu_start_selected();
        return;
    }
    func_00497980(0xC);
}
