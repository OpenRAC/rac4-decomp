#include "asm_func.h"

/* Submit a 512-quadword transfer and toggle the next buffer offset.
 * PAL takes inputs in $3, $11 and $14 and uses trapping addi.
 * No stack frame. The matching RAC3 PAL routine func_003A0A30
 * is marked handwritten in src/frontbin/3A0180.c. */
ASM_FUNC(func_00469F30,
    "    sw $14, 0x80($3)\n"
    "    addi $6, $0, 0x200\n"
    "    sw $6, 0x20($3)\n"
    "    xori $14, $14, 0x2000\n"
    "    sw $11, 0x10($3)\n"
    "    ori $6, $0, 0x100\n"
    "    jr $31\n"
    "    sw $6, 0($3)\n"
);
