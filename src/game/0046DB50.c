#include "common.h"
#include "asm_func.h"

/* The key frames of entry $4 of the class at $5: its offset table is at +0x1C, and the key frames lie behind the
 * halfword that says how far on they are. Returns 0 if $4 is negative.
 * Hand-written: it loads addresses with lwu, where SN GCC uses lw, clears $2 with addu where SN GCC uses daddu,
 * and works in $8 and $9 though $2 and $3 are free. */
ASM_FUNC(func_0046DB50,
    "    bltz $4, .L0046DB50_none\n"
    "    lwu $8, 0x1C($5)\n"
    "    sll $9, $4, 2\n"
    "    nop\n"
    "    addu $8, $8, $9\n"
    "    lwu $8, 0x4($8)\n"
    "    lhu $2, 0x0($8)\n"
    "    addiu $8, $8, 0x4\n"
    "    jr $31\n"
    "    addu $2, $2, $8\n"
    ".L0046DB50_none:\n"
    "    jr $31\n"
    "    addu $2, $0, $0\n"
);
