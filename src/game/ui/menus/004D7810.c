/* Set the gp-relative byte flag to 1, then pass the helper result and 23 to another helper. */
#include "common.h"
#include "names/game.h"

void func_0049B1A0(s32, s32);
s32 gui_context_current();
extern s8 D_0021FC11;

/* Sets a byte flag and calls func_0049B1A0 with page 0x17 for the current player. */
void func_004D7810(void) {
    D_0021FC11 = 1;
    func_0049B1A0(gui_context_current(), 0x17);
}
