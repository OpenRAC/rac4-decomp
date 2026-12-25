#include "common.h"

extern s32 D_2396F4_[];
#define D_2396F4 (D_2396F4_[0])

/* Stores a value in the overlay state field that the overlay update copies to D_00221324 every
   frame. */
void func_004599E8(s32 value) {
    D_2396F4 = value;
}
