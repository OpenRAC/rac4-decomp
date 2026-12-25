#include "common.h"
extern s32 D_00222DD4;
extern s16 D_0032C600[];
/* Returns the index of `class_id` in the first D_00222DD4 entries of D_0032C600, or 0xFF when it
   is not there. */
s32 func_L00_00670610(s16 class_id) {
    u8 i;
    for (i = 0; i < D_00222DD4; i++) {
        if (D_0032C600[i] == class_id) {
            return i;
        }
    }
    return 0xFF;
}
