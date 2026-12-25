/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_L00_0071BAF8();
s32 func_L00_0071BB90(s32, s32, s32);
s32 func_L00_0071BD08(s32, s32);

/* Sets up a screen's frame: pushes its layout, opens the frame with title `title` and help text
   `hint`, and counts one more user of it. */
void func_L00_0071BE28(s32 screen, s32 title, s32 hint) {
    func_L00_0071BAF8();
    func_L00_0071BB90(screen, title, hint);
    func_L00_0071BD08(screen, title);
}
