/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00498CF8();
s32 func_0049B2F8(s32, s32);
s32 gui_context_current();
extern s8 D_0021FC11_[];
#define D_0021FC11 (D_0021FC11_[0])

/* Clears a byte flag, sets another through func_00498CF8 and leaves the menus of the current
   player. */
void func_004D6140(void) {
    D_0021FC11 = 0;
    func_00498CF8();
    func_0049B2F8(gui_context_current(), -1);
}
