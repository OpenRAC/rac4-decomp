#include "common.h"



s32 func_L00_005DF120(s32);
s32 func_L00_005F4648(s32, s32);
extern s32 D_00223250_[];



/* Stores the slot's value and applies it to its model if one exists. */
void func_L00_007180A0(s32 value, s32 slot) {
    s32 temp_a0;

    temp_a0 = func_L00_005DF120(slot);
    D_00223250_[slot] = value;
    if (temp_a0 != 0) {
        func_L00_005F4648(temp_a0, value);
    }
}
