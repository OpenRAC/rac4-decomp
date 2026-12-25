#include "common.h"

/* Stores a value in entry index of a word array. */
void func_L00_0070C528(s32 *values, s32 index, s32 value) {
    values += index;
    *values = value;
}
