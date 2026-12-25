#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

s32 memcard_screen_state = 0;
extern u8 D_0021DD2C;
extern u8 D_002213E8;
extern void func_00465F18(void);

/* Changes the memory card screen state. State 3 also sets a flag, some states mark the screen as
   shown, and several clear the player's pending reply. */
void memcard_screen_set_state(s32 state)
{
    memcard_screen_state = state;
    if (state == 3) {
        D_0021DD2C = 1;
    }
    switch (state) {
    case 3:
    case 19:
    case 20:
    case 22:
    case 24:
    case 33:
        D_002213E8 = 1;
    case 8:
    case 15:
    case 26:
    case 27:
    case 31:
    case 32:
        func_00465F18();
        break;
    }
}
