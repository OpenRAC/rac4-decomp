#include "common.h"

/* Stores arg0 through the pointer held in the low word of arg1 when it is not null. */
void func_L00_00670F38(s32 arg0, s64 arg1) {
    s32 *temp_a1;

    temp_a1 = (s32 *) (s32) arg1;
    if (temp_a1 != 0) {
        *temp_a1 = arg0;
    }
}
