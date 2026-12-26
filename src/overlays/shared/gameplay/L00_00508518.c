/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004C2458 (src/levels/39_multiplayer_menu/L39_004C2458.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/level_00.h"

extern u8 tlsv1_base_method_table[];

/* Return the shared method table used to initialize the SSLv3 client. */
void *func_L00_00508518(void) {
    return tlsv1_base_method_table;
}
