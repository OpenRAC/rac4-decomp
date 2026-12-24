#include "common.h"
#include "asm_func.h"

/* Copy $6 bytes from $5 to $4 by doublewords, stored byte by byte.
 * Hand-written: the only register it uses is $8, though $2 and $3 are free, and it steps its three registers in
 * front of an empty delay slot. */
ASM_FUNC(func_01EB2C50,
    ".L01EB2C50_next_eight:\n"
    "    ld $8, 0x0($5)\n"
    "    sb $8, 0x0($4)\n"
    "    dsrl $8, $8, 8\n"
    "    sb $8, 0x1($4)\n"
    "    dsrl $8, $8, 8\n"
    "    sb $8, 0x2($4)\n"
    "    dsrl $8, $8, 8\n"
    "    sb $8, 0x3($4)\n"
    "    dsrl $8, $8, 8\n"
    "    sb $8, 0x4($4)\n"
    "    dsrl $8, $8, 8\n"
    "    sb $8, 0x5($4)\n"
    "    dsrl $8, $8, 8\n"
    "    sb $8, 0x6($4)\n"
    "    dsrl $8, $8, 8\n"
    "    sb $8, 0x7($4)\n"
    "    addiu $6, $6, -0x8\n"
    "    addiu $5, $5, 0x8\n"
    "    addiu $4, $4, 0x8\n"
    "    bgtz $6, .L01EB2C50_next_eight\n"
    "    nop\n"
    "    jr $31\n"
    "    nop\n"
);
