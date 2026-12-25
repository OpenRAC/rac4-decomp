#include "common.h"
#include "names/game.h"

/* Calls `memcard_screen_set_state` with 4 unless D_00171950 is 2, then with 0xC if D_21DAE4 has bits 0x806 set. */
extern void memcard_screen_set_state(s32);
extern s32 D_00171950_[];
#define D_00171950 (D_00171950_[0])
extern s32 D_21DAE4;

/* Memory card screen handler: goes to state 4 without a PS2 card, or to state 12 when request
   bits 0x806 are set. */
void func_004650C8(void) {
    if (D_00171950 != 2) {
        memcard_screen_set_state(4);
    } else if (D_21DAE4 & 0x806) {
        memcard_screen_set_state(0xC);
    }
}
