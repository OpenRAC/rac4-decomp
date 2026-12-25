/* If the word at offset 0x14 is nonzero call the helper with it; otherwise return zero. */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x14];
    s32 f14;
};

s32 func_L00_0069DA50(s32);

/* Sets the size of the label element if it exists and returns the result, else 0. */
s32 func_L00_00710F70(Type1 *label) {
    s32 temp_a0;
    s32 var_v0;

    temp_a0 = label->f14;
    var_v0 = 0;
    if (temp_a0 != 0) {
        var_v0 = func_L00_0069DA50(temp_a0);
    }
    return var_v0;
}
