#include "common.h"

/* Stores the main element handle of the widget. */
void func_L00_00710AB8(void *widget, s32 element) {
    *(s32 *)((u8 *)widget + 20) = element;
}
