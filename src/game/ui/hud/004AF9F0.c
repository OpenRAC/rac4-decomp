/* cflags: -mno-split-addresses */
#include "ui_object.h"

s32 func_00505B70(s32, s32);

/* Creates gui group 0xF0000 and stores it in context slot 0x17. */
void func_004AF9F0(void) {
    func_00506B70(0xF0000);
    func_00505B70(0x17, 0xF0000);
}
