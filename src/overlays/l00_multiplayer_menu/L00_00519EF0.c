#include "common.h"

// Call func_L00_00519F50(1, 0, 0, 0, 0).

extern s64 func_L00_00519F50(s32 flags, void **first, s32 *firstLength, void **second, s32 *secondLength);

s64 func_L00_00519EF0(void) {
    return func_L00_00519F50(1, NULL, NULL, NULL, NULL);
}
