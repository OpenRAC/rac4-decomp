#include "common.h"
#include "asm_func.h"

/* Seed the random generator: set D_0021DC80, which func_001633D0 and func_00163408 step.
 * Hand-written: it stands in front of these two hand-written routines and works, like them, in $8,
 * though $2 and $3 are free, which SN GCC hands out first. */
ASM_FUNC(func_001633C0,
    "    lui $8, %hi(D_0021DC80)\n"
    "    jr $31\n"
    "    sw $4, %lo(D_0021DC80)($8)\n"
);
