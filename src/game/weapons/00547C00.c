#include "common.h"

/* Returns 1 when the value lies between 1 and 31. */
s32 func_00547C00(s32 weapon) {
    return (u32) (weapon - 1) < 0x1FU;
}
