#include "common.h"

/* Sets the 16-bit value at 0x44 of the text widget's settings. */
void func_0050EF08(u8 *widget, s16 value) {
    *(s16 *)(*(u8 **)(widget + 0x40) + 0x44) = value;
}
