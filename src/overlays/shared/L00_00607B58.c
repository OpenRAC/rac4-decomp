#include "common.h"
#include "asm_func.h"

/* Go on with the function that the particle at $4 holds at 0x3C.
 * Hand-written: it jumps through $2 and leaves the return to the function it goes to. SN GCC 2.95 has no tail call
 * through a pointer for this processor: it opens a frame and uses jalr. It stands between func_L00_00607A60 and
 * func_00490BC8, which are hand-written. func_L00_006088B8 puts it into its table of functions. */
ASM_FUNC(func_L00_00607B58,
    "    lw $2, 0x3C($4)\n"
    "    nop\n"
    "    jr $2\n"
    "    nop\n"
);
