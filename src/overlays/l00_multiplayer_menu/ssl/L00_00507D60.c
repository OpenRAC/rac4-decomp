/* Ported from func_0012C078 in OpenRAC rac3-uya-decomp-pal (src/boot_elf/core/12C078.c, GPL-3): the rac3 contributors' C, renamed to rac4's symbols. */
/* cflags: -O2 -G0 */
#include "common.h"
extern u8 D_00499D08[];

/* Returns the address of the static object at D_00499D08. */
void *func_L00_00507D60(void) {
    return D_00499D08;
}
