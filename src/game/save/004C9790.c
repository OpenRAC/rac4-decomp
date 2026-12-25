#include "common.h"

s32 func_00497980(s32);
extern s32 D_30E9D8_[];
#define D_30E9D8 (D_30E9D8_[0])

/* Same as func_004C96D8: puts the save dialog into state 0x1B and calls func_00497980 with 0xC. */
void func_004C9790(void) {
    D_30E9D8 = 0x1B;
    func_00497980(0xC);
}
