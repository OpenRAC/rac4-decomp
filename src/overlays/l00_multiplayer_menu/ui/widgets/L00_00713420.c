#include "common.h"

/* Stores the text pointer and returns 0. */
s32 func_L00_00713420(void *line, s32 text) {
    *(s32*)((u8*)line + 0x5c) = text; return 0;
}
