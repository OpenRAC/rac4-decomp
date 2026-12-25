#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 memcard_screen_reply;

void memcard_screen_set_state();                                 /* extern */
void func_00465DF8();                                 /* extern */

/* Unless the memory card screen's reply is 3, calls func_00465DF8 with 0 and sets the screen to
   state 4. */
void func_L00_005D6158(void) {
    if (memcard_screen_reply != 3) {
        func_00465DF8(0);
        memcard_screen_set_state(4);
    }
}
