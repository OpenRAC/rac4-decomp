#include "common.h"
#include "asm_func.h"

/* Multiply two 512-byte numbers modulo a third one. Hand-written: it saves $ra with sq beside
 * $a3 and $a0 with sd, and frees the stack before a return with an empty delay slot; none of
 * the 13,400 matched C functions does either. */
ASM_FUNC(func_01EADF8C,
    "    addiu $29, $29, -0x20\n"
    "    sq $31, 0x10($29)\n"
    "    sd $7, 0x8($29)\n"
    "    jal func_01EADE5C\n"
    "    sd $4, 0x0($29)\n"
    "    ld $5, 0x8($29)\n"
    "    jal func_01EADA78\n"
    "    ld $4, 0x0($29)\n"
    "    lq $31, 0x10($29)\n"
    "    addiu $29, $29, 0x20\n"
    "    jr $31\n"
    "    nop\n"
);
