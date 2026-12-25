#include "common.h"

extern s32 func_004FC518(void);
extern s16 D_00171B5C_[];
#define D_00171B5C (D_00171B5C_[0])

/* Returns the points summed by func_004FC518 minus the 16-bit value D_00171B5C, probably the
   points still to spend. */
s32 func_004FC650(void) {
    return func_004FC518() - D_00171B5C;
}
