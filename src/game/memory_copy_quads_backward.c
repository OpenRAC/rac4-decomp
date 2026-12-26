#include "common.h"
#include "asm_func.h"

/* Copy $6 bytes from $5 to $4 by quadwords, from the end to the start.
 * Hand-written: it adds with trapping add and addi, which SN GCC never emits. rac3's func_L01_0040E2B0 is the same
 * routine and is assembly there. */
ASM_FUNC(func_00453808,
    "    add $4, $4, $6\n"
    "    add $5, $5, $6\n"
    ".L00453808_next_quad:\n"
    "    lq $3, -0x10($5)\n"
    "    addi $5, $5, -0x10\n"
    "    addi $4, $4, -0x10\n"
    "    addi $6, $6, -0x10\n"
    "    sq $3, 0x0($4)\n"
    "    nop\n"
    "    bgtz $6, .L00453808_next_quad\n"
    "    nop\n"
    "    jr $31\n"
    "    nop\n"
);
