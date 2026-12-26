#include "common.h"
#include "names/levels.h"

/* Wrapper: calls func_005E6028 with a3 = -1, passing a0 to a2 through. */
extern void func_005E6028();

/* Passes its three arguments on with a fourth argument of -1. */
void hud_popup_show_time_default(s32 a0, s32 a1, s32 a2) {
    func_005E6028(a0, a1, a2, -1);
}
