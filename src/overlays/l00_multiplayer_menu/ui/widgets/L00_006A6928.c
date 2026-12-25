#include "common.h"

/* Stores two floats at offsets 0x58 and 0x5C of the object. */
void func_L00_006A6928(u8 *element, f32 first, f32 second) {
    *(f32 *)(element + 0x58) = first;
    *(f32 *)(element + 0x5C) = second;
}
