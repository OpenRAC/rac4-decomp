#include "common.h"

/* Returns the widget's word at offset 0xA4. */
s32 func_01EF3DF4(void *widget) {
    return *(s32 *)((u8 *)widget + 164);
}
