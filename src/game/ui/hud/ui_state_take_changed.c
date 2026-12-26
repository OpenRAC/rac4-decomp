/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/game.h"

/* Tests the byte at offset 8 and clears it; returns 1 if it was set, else 0. */
s32 ui_state_take_changed(char *object) {
    if (!*(u8*)(object+8)) return 0;
    *(u8*)(object+8)=0;
    return 1;
}
