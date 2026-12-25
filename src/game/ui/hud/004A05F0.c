/* cflags: -mno-split-addresses */
#include "ui_object.h"
#include "names/game.h"

s32 func_0049C620(s32, s32);
s32 func_0049D430(s32, s32);
s32 func_0049E048(s32, s32);
s32 func_0049F040(s32, s32);
s32 func_004A0220(s32, s32);
s32 gui_context_current();
s32 func_00505B70(s32, s32);

/* Builds the current context's boxes, windows, message box, plate and list and registers each
   group on the page. */
void func_004A05F0(void) {
    s32 context;

    context = gui_context_current();
    func_00506B70(0x100000);
    func_0049C620(0x100000, context);
    func_00505B70(0x15, 0x100000);
    func_00506B70(0x110000);
    func_0049D430(0x110000, context);
    func_00505B70(0xE, 0x110000);
    func_00506B70(0x120000);
    func_0049E048(0x120000, context);
    func_00505B70(0x13, 0x120000);
    func_00506B70(0x130000);
    func_0049F040(0x130000, context);
    func_00505B70(0x14, 0x130000);
    func_00506B70(0x140000);
    func_004A0220(0x140000, context);
    func_00505B70(0x12, 0x140000);
}
