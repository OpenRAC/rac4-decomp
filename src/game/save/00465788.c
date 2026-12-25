#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void memcard_screen_set_state(int);
extern void func_00465F18(void);
extern u8 memcard_state[];
extern s32 D_21DAE4;

/* Clear the flag bit 4 in D_21DAE4, then raise the pending events for the state block. */
void func_00465788(void) {
    u8 *w;
    s32 tmp;

    tmp = D_21DAE4 & ~4;
    D_21DAE4 = tmp;
    w = memcard_state;
    if (*(s32 *)(w + 0x1C4) == 2) {
        if (*(s32 *)(w + 0x1CC) < 0) {
            if (*(s32 *)(w + 0x1D4) != 0) {
                func_00465F18();
                memcard_screen_set_state(0x16);
            } else {
                memcard_screen_set_state(2);
            }
        }
    }
}
