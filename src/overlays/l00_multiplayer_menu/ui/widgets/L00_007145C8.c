#include "common.h"

/* Stores the range and step, then calls the set value method. */
void func_L00_007145C8(void *spinner, s32 value, s32 minimum, s32 maximum, s32 step) {
    void *obj;
    void (*cb)(void *, s32);
    *(s32 *)((u8 *)spinner + 0x68) = minimum;
    *(s32 *)((u8 *)spinner + 0x6C) = maximum;
    *(s32 *)((u8 *)spinner + 0x70) = step;
    obj = *(void **)((u8 *)spinner + 0x58);
    cb = *(void (**)(void *, s32))((u8 *)obj + 0xD4);
    cb(spinner, value);
}
