#include "common.h"

/* Sets the object's word at offset 0x98. */
void func_01EF589C(void *object, s32 value) {
    *(s32 *)((u8 *)object + 152) = value;
}
