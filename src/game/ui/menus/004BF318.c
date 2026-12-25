#include "common.h"

extern s32 func_004BF3A8(void);
extern s32 func_004BF4F0(void);
extern s32 func_004BF658(void);
extern s32 func_004BF7D8(void);
extern s32 func_004BF8E0(void);
extern s32 func_004BF718();

/* Picks the list entry to select by trying the finder functions in order, returning 0 when none
   matches. */
s32 func_004BF318(void) {
    s32 index;

    index = func_004BF8E0();
    if (index == -1) {
        index = func_004BF7D8();
        if (index == -1) {
            index = func_004BF718();
            if (index == -1) {
                index = func_004BF658();
                if (index == -1) {
                    index = func_004BF4F0();
                    if (index == -1) {
                        index = func_004BF3A8();
                    }
                }
            }
        }
    }
    return (index == -1) ? 0 : index;
}
