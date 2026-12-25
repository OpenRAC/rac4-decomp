#include "asm_func.h"

/* Enable the DMA controller and clear the quadword counts for
 * channels 0 through 4, 8 and 9. Channel offsets are unsigned.
 * Retail has no stack frame and uses trapping add with a base in $1
 * for each channel address, a sequence SN GCC does not emit.
 * OpenRAC/rac3-decomp marks the PAL twin func_003A0258 in
 * src/frontbin/3A0180.c as handwritten assembly. */
ASM_FUNC(func_004698D8,
    "    lui $2, %hi(D_10000000)\n"
    "    ori $2, $2, %lo(D_10000000 + 0xE020)\n"
    "    lw $1, 0($2)\n"
    "    ori $1, $1, 0x200\n"
    "    sw $1, 0($2)\n"
    "    nop\n"
    "    lui $2, %hi(D_10000000)\n"
    "    ori $2, $2, %lo(D_10000000 + 0xE000)\n"
    "    ori $1, $0, 1\n"
    "    sw $1, 0($2)\n"
    "    lui $1, %hi(D_10000000)\n"
    "    ori $2, $0, %lo(D_10000000 + 0x8000)\n"
    "    add $2, $1, $2\n"
    "    sw $0, 0x20($2)\n"
    "    ori $2, $0, %lo(D_10000000 + 0x9000)\n"
    "    add $2, $1, $2\n"
    "    sw $0, 0x20($2)\n"
    "    ori $2, $0, %lo(D_10000000 + 0xA000)\n"
    "    add $2, $1, $2\n"
    "    sw $0, 0x20($2)\n"
    "    ori $2, $0, %lo(D_10000000 + 0xB000)\n"
    "    add $2, $1, $2\n"
    "    sw $0, 0x20($2)\n"
    "    ori $2, $0, %lo(D_10000000 + 0xB400)\n"
    "    add $2, $1, $2\n"
    "    sw $0, 0x20($2)\n"
    "    ori $2, $0, %lo(D_10000000 + 0xD000)\n"
    "    add $2, $1, $2\n"
    "    sw $0, 0x20($2)\n"
    "    ori $2, $0, %lo(D_10000000 + 0xD400)\n"
    "    add $2, $1, $2\n"
    "    sw $0, 0x20($2)\n"
    "    nop\n"
    "    jr $31\n"
    "    nop\n"
);
