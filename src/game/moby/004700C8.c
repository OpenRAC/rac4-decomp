#include "common.h"
#include "asm_func.h"

/* Split the colour at +0x3C of $4 into red, green and blue: words at $5, $6 and $7.
 * Hand-written: it loads the word with lwu, where SN GCC uses lw, and works in $8 to $11 though $2 and $3 are
 * free. */
ASM_FUNC(func_004700C8,
    "    lwu $8, 0x3C($4)\n"
    "    srl $10, $8, 8\n"
    "    andi $9, $8, 0xFF\n"
    "    srl $11, $8, 16\n"
    "    sw $9, 0x0($5)\n"
    "    andi $10, $10, 0xFF\n"
    "    sw $10, 0x0($6)\n"
    "    andi $11, $11, 0xFF\n"
    "    jr $31\n"
    "    sw $11, 0x0($7)\n"
);
