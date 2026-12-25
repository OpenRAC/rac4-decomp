#include "common.h"

/* Stores the word at +0x10 of the widget. */
void func_L00_00710AC0(void *widget, s32 id_base) {
    *(s32 *)((u8 *)widget + 16) = id_base;
}
