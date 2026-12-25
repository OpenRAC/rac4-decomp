#include "ui_object.h"

s32 func_0049C620(s32, s32);
s32 func_0049D430(s32, s32);
s32 func_0049E048(s32, s32);
s32 func_0049F040(s32, s32);
s32 func_00505B70(s32, s32);

/* Builds the shared context's boxes, windows, plate and message box and registers each group on
   the page. */
void func_0049B808(void) {
    func_00506B70(0x100000);
    func_0049C620(0x100000, 4);
    func_00505B70(0x15, 0x100000);
    func_00506B70(0x110000);
    func_0049D430(0x110000, 4);
    func_00505B70(0xE, 0x110000);
    func_00506B70(0x130000);
    func_0049F040(0x130000, 4);
    func_00505B70(0x14, 0x130000);
    func_00506B70(0x120000);
    func_0049E048(0x120000, 4);
    func_00505B70(0x13, 0x120000);
}
