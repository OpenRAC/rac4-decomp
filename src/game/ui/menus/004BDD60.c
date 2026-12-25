/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_00497980(s32);
s32 func_004BDDF8();

/* Message box callback: accepting starts the selected destination, rejecting plays menu sound
   12. */
void func_004BDD60(void *accepted) {
    if (accepted != NULL) {
        func_004BDDF8();
        return;
    }
    func_00497980(0xC);
}
