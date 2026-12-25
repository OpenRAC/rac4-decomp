#include "common.h"
#include "names/game.h"

void func_0043D918();                                 /* extern */
void callback_lists_clear();                                  /* extern */
extern s32 D_00221228;

/* Clears the callback lists, resets a flag and calls func_0043D918 with 0. */
void func_004E5590(void) {
    callback_lists_clear();
    D_00221228 = 0;
    func_0043D918(0);
}
