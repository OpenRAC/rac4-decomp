/* Invoke the helper with zero if the observed byte flag is set, otherwise four. */
#include "common.h"

extern u8 D_0021E6F8;
s32 func_L00_006268E8(s32);

/* Calls func_L00_006268E8 with 0 when the byte at D_0021E6F8 is set, otherwise with 4. */
void func_L00_00652670(void) {
    func_L00_006268E8((D_0021E6F8 != 0) ? 0 : 4);
}
