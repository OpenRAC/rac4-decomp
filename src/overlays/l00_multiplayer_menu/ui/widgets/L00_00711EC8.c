#include "common.h"

/* Sets the byte at +0x14A4 of the choice row. */
void func_L00_00711EC8(void *row, s8 value) {
    *(s8 *)((u8 *)row + 5284) = value;
}
