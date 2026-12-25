#include "common.h"

/* Returns the byte at +0x14A4 of the choice row. */
u8 func_L00_00711ED0(void *row) {
    return *(u8 *)((u8 *)row + 5284);
}
