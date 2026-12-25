#include "common.h"

void func_00497980();                                 /* extern */
void func_004BB958();                                  /* extern */

/* Answers the arena menu's prompt: with a nonzero argument probably plays menu sound 0xE and
   accepts, otherwise plays sound 0xC. */
void func_L00_006437A0(s32 confirmed) {
    if (confirmed != 0) {
        func_00497980(0xE);
        func_004BB958();
        return;
    }
    func_00497980(0xC);
}
