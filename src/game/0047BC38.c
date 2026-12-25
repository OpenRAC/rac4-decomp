#include "common.h"

extern void *func_00476690();
/* Stores a 16-bit value at +0x2C of a moby's damage record, when it has one. */
void func_0047BC38(s32 moby, s32 value) {
    void *record;

    record = func_00476690();
    if (record != NULL) {
        *(s16 *)((u8 *)record + 0x2C) = value;
    }
}
