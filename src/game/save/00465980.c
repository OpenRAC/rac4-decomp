#include "common.h"
#include "names/game.h"

extern void memcard_screen_set_state(int);
extern s32 D_00171950_[];
#define D_00171950 (D_00171950_[0])
extern s32 D_21DADC;

/* Calls `memcard_screen_set_state` with 4, or with 7 when the second global matches the first at 2. */
void func_00465980(void) {
    if (D_00171950 != 2) {
        memcard_screen_set_state(4);
    } else if (D_21DADC == D_00171950) {
        memcard_screen_set_state(7);
    }
}
