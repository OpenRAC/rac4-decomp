#include "common.h"

s32 func_00154AC8();                                /* extern */
void func_00154B58();                                  /* extern */

/* Calls func_00154B58, then returns 1 if func_00154AC8 returns 0. */
s32 func_004602C0(void) {
    func_00154B58();
    return func_00154AC8() == 0;
}
