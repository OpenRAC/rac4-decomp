#include "common.h"
#include "asm_func.h"

/* Loads the quadword that $16 points at, then clears $16. Nothing calls it.
 * Hand-written: it reads $16, a register that a caller owns and that no argument comes in, and clears it with
 * `por $16, $0, $0` in the return's delay slot without having saved it; SN GCC restores $16 before it returns. It
 * stands behind func_0046A228 and func_0046A248, which switch the processor's mode and are hand-written too. */
ASM_FUNC(func_0046A268,
    "    lq $16, 0x0($16)\n"
    "    jr $31\n"
    "    por $16, $0, $0\n"
);
