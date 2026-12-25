#include "common.h"
#include "asm_func.h"

/* Start the vector unit's program at 0xF40; what it makes stays in the vector registers.
 * Hand-written: it returns nothing that C can see, and a vnop fills the delay slot of the return, where no
 * compiler puts vector code. */
ASM_FUNC(func_004FE4D8,
    "    vcallms 0xF40\n"
    "    nop\n"
    "    jr $31\n"
    "    vnop\n"
);
