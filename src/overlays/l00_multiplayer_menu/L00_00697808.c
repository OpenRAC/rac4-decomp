#include "common.h"

// Store value at +0x2670 of *object when it is not negative.

typedef struct Type2 {
    char _p0[0x2670];
    s32 f2670;
} Type2;

/* Sets the field at +0x2670 of the object `object` points to, unless the value is negative. */
void func_L00_00697808(Type2 **object, s32 value) {
    if (value >= 0) {
        (*object)->f2670 = value;
    }
}
