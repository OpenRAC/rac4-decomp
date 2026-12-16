/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004BBBA0 (L39); names from relocations vs retail. */
#include "common.h"


extern s32 D_00466804[];

extern void func_L00_004F84C8(s32, s32, s32, s32, s32);

void func_L00_004F79A0(void) {
    if (D_00466804[0] != 0) {
        ((void (*)(void))D_00466804[0])();
    } else {
        func_L00_004F84C8(26, 112, 14, 0, 0);
    }
}
