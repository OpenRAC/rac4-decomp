/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_006E0B18 (src/levels/39_multiplayer_menu/L39_006E0B18.c, GPL-3.0), the same code in both games. */
#include "common.h"

extern void func_L00_005666A0();

/* Forward the rating callback to the two-team calculation. The matched
 * wrapper leaves its arguments implicit. */
void func_L00_00566318(void) {
    func_L00_005666A0();
}
