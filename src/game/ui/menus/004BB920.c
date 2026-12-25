/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_00497980(s32);
s32 func_004BB958();

/* Message box callback: accepting plays sound 14 and starts the challenge, rejecting plays sound
   12. */
void func_004BB920(void *accepted) {
    if (accepted != NULL) {
        func_00497980(0xE);
        func_004BB958();
        return;
    }
    func_00497980(0xC);
}
