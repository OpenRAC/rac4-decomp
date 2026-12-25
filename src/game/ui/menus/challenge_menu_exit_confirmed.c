#include "common.h"
#include "names/game.h"

extern s8 D_0021F93A;
extern s8 D_0021F939;

void func_00497980();                                 /* extern */
void func_00498CF8();                                  /* extern */
void func_004C5B20();                                  /* extern */
extern s8 D_0021F938;

/* Message box callback for leaving: on yes clears the three flag bytes, plays sound 14 and calls
   func_004C5B20; on no plays sound 12. */
void challenge_menu_exit_confirmed(s32 confirmed) {
    if (confirmed != 0) {
        func_00498CF8();
        D_0021F93A = 0;
        D_0021F939 = 0;
        D_0021F938 = 0;
        func_00497980(0xE);
        func_004C5B20();
        return;
    }
    func_00497980(0xC);
}
