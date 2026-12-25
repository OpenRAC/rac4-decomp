#include "common.h"

s32 func_00437E40();                                /* extern */

/* Returns the address from func_00437E40 plus index times 0xD0800. */
s32 func_00437E70(s32 index) {
    return func_00437E40() + (index * 0xD0800);
}
