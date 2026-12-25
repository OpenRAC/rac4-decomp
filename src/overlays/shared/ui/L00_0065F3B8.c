#include "common.h"

s32 func_005BCAE0(void *, s32, s32);
extern s32 D_00324698[];
#define D_31D100 (D_00324698[0])

/* Clears the 0x14A0 bytes at D_00324698. */
void func_L00_0065F3B8(void) {
    func_005BCAE0(&D_31D100, 0, 0x14A0);
}
