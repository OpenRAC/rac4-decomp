#include "common.h"
#include "names/levels.h"

/* Returns 1 when the byte at 0x20 (a moby's state) is 1. */
s32 weapon_loan_is_active(void *moby) {
    return *(u8*)((u8*)moby + 0x20) == 0x1;
}
