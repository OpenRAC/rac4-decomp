#include "common.h"

/* Sets the widget's word at offset 0xA4. */
void func_01EF3DEC(void *widget, s32 value) {
    *(s32 *)((u8 *)widget + 164) = value;
}
