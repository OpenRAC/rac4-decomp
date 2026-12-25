#include "common.h"

/* Returns the word at +0x28, probably a guber's team. */
s32 func_00540AD8(void *guber) {
    return *(s32 *)((u8 *)guber + 40);
}
