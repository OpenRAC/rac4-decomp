#include "common.h"

/* Returns the word at +0x10 of the widget. */
s32 func_L00_00710AC8(void *widget) {
    return *(s32 *)((u8 *)widget + 16);
}
