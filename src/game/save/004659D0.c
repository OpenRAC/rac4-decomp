#include "common.h"
#include "names/game.h"

extern void memcard_screen_set_state(int);
extern s32 D_00171950_[];
#define D_00171950 (D_00171950_[0])
extern s32 D_21DADC;

/* Calls `memcard_screen_set_state` with 4 when the first global is not 2, or with 0xE when the second is set. */
void func_004659D0(void) {
    if (D_00171950 != 2) {
        memcard_screen_set_state(4);
    } else if (D_21DADC != 0) {
        memcard_screen_set_state(0xE);
    }
}
