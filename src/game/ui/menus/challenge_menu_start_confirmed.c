/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00497980(s32);
s32 challenge_menu_start_selected();

/* Message box callback: on yes plays sound 14 and starts the selected challenge; on no plays
   sound 12. */
void challenge_menu_start_confirmed(s32 confirmed) {
    if (confirmed != 0) {
        func_00497980(0xE);
        challenge_menu_start_selected();
        return;
    }
    func_00497980(0xC);
}
