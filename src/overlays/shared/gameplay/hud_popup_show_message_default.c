#include "common.h"
#include "names/levels.h"

/* Tail-free wrapper: calls func_005E5BE0 with a2 = -1, passing a0 and a1 through. */
extern void func_005E5BE0();

/* Passes its two arguments on with a third argument of -1. */
void hud_popup_show_message_default(s32 a0, s32 a1) {
    func_005E5BE0(a0, a1, -1);
}
