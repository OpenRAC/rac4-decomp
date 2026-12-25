#include "common.h"

/* Stores the byte at +0x240 and returns 1. */
s32 func_L00_00716D80(void *field, u8 value) {
    *(u8*)((u8*)field + 0x240) = value; return 0x1;
}
