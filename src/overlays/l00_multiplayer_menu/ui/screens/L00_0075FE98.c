#include "common.h"

/* Returns whether the ladder screen's selected category (at 0x274) is 8, the clan category. */
s32 func_L00_0075FE98(u8 *menu) {
    return *(s32 *)(menu + 0x274) == 8;
}
