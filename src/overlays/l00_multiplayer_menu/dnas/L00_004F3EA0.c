/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_00498C88;
extern s32 D_00498D84;
extern void func_00126BD0(s32);

/* Signal the timeout thread from the alarm callback and mark the timer idle.
 * Return zero. */
s32 func_L00_004F3EA0(void) {
    func_00126BD0(D_00498C88);
    D_00498D84 = -1;
    return 0;
}
