#include "common.h"

s32 func_L01_00465E98(u8 *a0);

/* Returns 1.0 when func_L01_00465E98 reports the moby's flag set, else 0.0; probably the
   progress value of an interface. */
f32 func_L01_00465E68(u8 *moby) {
    if (!func_L01_00465E98(moby)) {
        return 0.0f;
    }
    return 1.0f;
}
