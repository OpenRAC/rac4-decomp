#include "common.h"

extern s32 D_004CF008[];

/* Returns the word at `index` in the table at D_004CF008, which vehicles use as their color
   value. */
s32 func_L00_006F5670(s32 index) {
    return D_004CF008[index];
}
