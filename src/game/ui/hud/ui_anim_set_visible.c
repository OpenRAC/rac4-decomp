#include "common.h"
#include "names/game.h"

// Store the byte at +0x24.
void ui_anim_set_visible(void *arg0, s8 arg1) {
    *(s8 *)((u8 *)arg0 + 0x24) = arg1;
}
