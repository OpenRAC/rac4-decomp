#include "common.h"

extern s32 D_004B38E8[];

/* Return entry index of the table at D_004B38E8, or -1 for the entries 8 and 9 it leaves out. */
s32 func_L00_00654E58(s32 index) {
    if (index == 8 || index == 9) {
        return -1;
    }
    return D_004B38E8[index];
}
