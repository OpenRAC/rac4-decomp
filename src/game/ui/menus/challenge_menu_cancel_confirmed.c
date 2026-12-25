#include "common.h"
#include "names/game.h"

void func_00497980();                                 /* extern */
void func_004C5B20();                                  /* extern */
extern s8 D_0021F938;

/* Message box callback: on yes clears D_0021F938, plays sound 14 and calls func_004C5B20; on no
   plays sound 12. */
void challenge_menu_cancel_confirmed(s32 confirmed) {
    if (confirmed != 0) {
        D_0021F938 = 0;
        func_00497980(0xE);
        func_004C5B20();
        return;
    }
    func_00497980(0xC);
}
