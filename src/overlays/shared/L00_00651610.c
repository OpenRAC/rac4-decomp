#include "common.h"

s32 func_0061F260(s32);
extern s32 D_003147D8[];
#define D_30E9D8 (D_003147D8[0])

/* Writes 0x1B to the word D_003147D8 and calls func_0061F260 with 12. */
void func_L00_00651610(void) {
    D_30E9D8 = 0x1B;
    func_0061F260(0xC);
}
