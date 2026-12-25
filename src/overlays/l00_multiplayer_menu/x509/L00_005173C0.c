#include "common.h"

/* Stores the verify callback at +0x10 of the certificate store and returns 1. */
s32 func_L00_005173C0(u8 *store, s32 callback) {
    *(s32 *)(store + 0x10) = callback;
    return 1;
}
