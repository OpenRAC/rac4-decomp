/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_00497980(s32);
s32 func_004A2698(s32);

/* Menu callback: plays sound 0x10 and applies setting value 2. */
void func_004A2870(void) {
    func_00497980(0x10);
    func_004A2698(2);
}
