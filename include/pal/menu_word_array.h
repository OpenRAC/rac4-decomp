#ifndef PAL_MENU_WORD_ARRAY_H
#define PAL_MENU_WORD_ARRAY_H

#include "common.h"

typedef struct WordArray {
    s32 count;
    s32 *values;
} WordArray;

s32 func_L00_0051B138(WordArray **array, s32 index);

s32 func_L00_0051B048(WordArray **array, s32 index, s32 value);

#endif
