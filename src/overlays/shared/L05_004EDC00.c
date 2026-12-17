/* cflags:  */
/* C from the PAL source src/pal/overlays/l05_dark_cathedral/L05_004F0FD8.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

extern s32 func_L01_004D9120(void *);
extern s32 func_L01_00585BB0(void *);
extern s32 func_L01_00585D40(void *);
extern s32 func_00473A88(void *, s32, s32);

void func_L05_004EDC00(u8 *arg0) {
    if (func_L01_00585D40(arg0) == 0) {
        if (arg0[0x20] == 0) {
            func_L01_004D9120(arg0);
        }
        if (arg0[0x20] == 1 && func_L01_00585BB0(arg0) != 0) {
            func_00473A88(arg0, 2, -1);
        }
    }
}
