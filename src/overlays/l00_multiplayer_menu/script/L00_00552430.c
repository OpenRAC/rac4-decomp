/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004C2458 (src/levels/39_multiplayer_menu/L39_004C2458.c, GPL-3.0), the same code in both games. */
#include "common.h"

extern u8 D_004A3A70[];

/* Return the shared method table used to initialize the SSLv3 client. */
void *func_L00_00552430(void) {
    return D_004A3A70;
}
