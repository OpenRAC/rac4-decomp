#include "common.h"

/* Subtract the first table entry from id that fits, scanning down from the table end. */
extern s16 D_003DB0A0[];

s32 func_004E2AF8(s32 id) {
    s32 result = id;
    s32 i;
    if (result >= 100) {
        i = 0x4F;
        do {
            s16 offset = D_003DB0A0[i];
            if (result >= offset && offset != 0) {
                result -= offset;
                break;
            }
            i--;
        } while (i >= 0);
    }
    return result;
}
