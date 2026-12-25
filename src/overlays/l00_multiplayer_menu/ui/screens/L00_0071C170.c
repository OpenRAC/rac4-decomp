#include "common.h"

/* Stores `arg1` at +0xA4. */
void func_L00_0071C170(void *screen, s32 arg1) {
    *(s32 *)((u8 *)screen + 164) = arg1;
}
