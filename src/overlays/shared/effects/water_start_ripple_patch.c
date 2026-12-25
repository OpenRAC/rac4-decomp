/* cflags: -G0 */
#include "common.h"
#include "names/levels.h"

extern void func_005D7CE0(s32, s32, s32);

/* Starts a ripple patch with a third argument of 0. */
void water_start_ripple_patch(s32 arg0, s32 arg1) {
    func_005D7CE0(arg0, arg1, 0);
}
