/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern s32 (*D_00498EAC[])(void);

/* Call the function that D_00498EAC holds and return its result. */
s32 func_L00_004FAD28(void) {
    return D_00498EAC[0]();
}
