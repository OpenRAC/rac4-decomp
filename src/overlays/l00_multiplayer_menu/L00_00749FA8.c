#include "common.h"

/* Sets the byte at 0x66C to one. */
void func_L00_00749FA8(u8 *object) {
    object[0x66C] = 1;
}
