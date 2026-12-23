/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004F56A0 (src/levels/39_multiplayer_menu/L39_004F5670.c, GPL-3.0), the same code in both games. */
#include "common.h"

extern void func_003FEF38();

/* Calls func_003FEF38 and returns 0. */
s32 func_003FDCC0(void) {
    func_003FEF38();
    return 0;
}
