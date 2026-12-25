/* cflags: @ee29 -O2 -G0 */
#include "menu_lookup.h"

extern MenuLookupSpec *func_L00_005482A8(void);

/* Runs the decoder with the second specification and the four arguments. */
s32 func_L00_00548240(s32 a, s32 b, s32 c, s32 d)
{
    return run_menu_lookup(func_L00_005482A8, a, b, c, d);
}
