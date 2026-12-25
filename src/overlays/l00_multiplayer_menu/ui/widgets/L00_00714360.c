#include "common.h"

/* Stores the byte at +0x10E7A. */
void func_L00_00714360(u8 *list, u8 value) {
    *(u8 *)(list + 0x10E7A) = value;
}
