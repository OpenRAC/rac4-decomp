#include "common.h"

// Set the value +0x60 to value clamped to [+0x68, +0x6C] (0 for value 0 in mode 1) and copy it to +0x64.

typedef struct Type1 {
    char _p0[0x60];
    s32 f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    char _p70[0x74 - 0x70];
    u8 f74;
} Type1;

/* Sets the value clamped to the range (0 is allowed when the wrap byte is 1) and copies it to
   the previous value. */
void func_L00_00714578(Type1 *spinner, s32 value) {
    if (value == 0 && spinner->f74 == 1) {
        spinner->f60 = 0;
    } else if (spinner->f6C < value) {
        spinner->f60 = spinner->f6C;
    } else if (value < spinner->f68) {
        spinner->f60 = spinner->f68;
    } else {
        spinner->f60 = value;
    }
    spinner->f64 = spinner->f60;
}
