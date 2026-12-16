/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39 (tier A-shape, constants differ); ported, constants fixed by hand. */
#include "common.h"


extern s32 func_L00_004FAAF0(void *, s32, s32, char *, s32);
extern char D_004AFCE8[];
void func_L00_005305F8(s32 *a) {
    func_L00_004FAAF0(a + 5, 1, 3, D_004AFCE8, 0x61);
}
