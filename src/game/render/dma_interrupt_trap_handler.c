#include "asm_func.h"

/* Trap on entry to the second DMA handler. If execution resumes,
 * read channel 1 CHCR and TADR into $4 and $5, synchronize and
 * re-enable interrupts before returning zero.
 * Retail opens no frame and uses break 0,1 followed by a sync/ei exit.
 * OpenRAC/rac3-decomp marks the matching PAL twin func_003A9C40
 * as handwritten in src/frontbin/3A9050.c. */
ASM_FUNC(func_004E8268,
    "    break 0, 1\n"
    "    nop\n"
    "    lui $2, %hi(D_10000000)\n"
    "    lui $3, %hi(D_10000000)\n"
    "    ori $2, $2, %lo(D_10000000 + 0x9000)\n"
    "    ori $3, $3, %lo(D_10000000 + 0x9030)\n"
    "    lw $4, 0($2)\n"
    "    lw $5, 0($3)\n"
    "    sync\n"
    "    ei\n"
    "    jr $31\n"
    "    daddu $2, $0, $0\n"
);
