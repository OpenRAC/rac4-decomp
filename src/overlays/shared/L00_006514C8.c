#include "common.h"

s32 func_005BCAE0(void *, s32, s32);
extern s32 D_003147D8[];
#define D_30E9D8 (D_003147D8[0])

/* Clears the 0x18 bytes at D_003147D8. */
void func_L00_006514C8(void) {
    func_005BCAE0(&D_30E9D8, 0, 0x18);
}
