/* cflags: -G0 */
#include "common.h"

extern void func_00497438(s32, s32, s32);

/* Sets the menu lock of a player to the given value with no allowed owner. */
void func_00496BB0(s32 player, s32 lock) {
    func_00497438(player, lock, 0);
}
