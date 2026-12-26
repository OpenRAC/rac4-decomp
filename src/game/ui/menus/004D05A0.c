/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern void cheat_menu_change_value(void *, s32);

/* Option handler of the cheat menu: forwards to `cheat_menu_change_value`, which steps the value. */
void func_004D05A0(void *object, s32 reverse) {
    cheat_menu_change_value(object, reverse);
}
