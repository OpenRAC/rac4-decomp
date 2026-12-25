#include "common.h"

/* Sets the object's word at offset 0x78. */
void func_01EF588C(void *object, s32 value) {
    *(s32 *)((u8 *)object + 120) = value;
}
