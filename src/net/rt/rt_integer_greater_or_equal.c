#include "common.h"
#include "asm_func.h"

/* Tell whether the first 512-byte number is at least as large as the second. Hand-written: it
 * is a leaf and still saves the scratch registers $v1, $t0 and $t1 with sq and restores them,
 * which none of the 13,400 matched C functions does; it clears $v0 with or and sets it with
 * ori. */
ASM_FUNC(func_01EAD6AC,
    "    addiu $29, $29, -0x30\n"
    "    sq $3, 0x0($29)\n"
    "    sq $8, 0x10($29)\n"
    "    sq $9, 0x20($29)\n"
    "    addiu $3, $0, 0x80\n"
    "    addiu $4, $4, 0x1FC\n"
    "    addiu $5, $5, 0x1FC\n"
    ".Lead6ac_next_word:\n"
    "    lwu $8, 0x0($4)\n"
    "    lwu $9, 0x0($5)\n"
    "    addiu $3, $3, -0x1\n"
    "    sltu $2, $9, $8\n"
    "    bgtz $2, .Lead6ac_done\n"
    "    addiu $4, $4, -0x4\n"
    "    sltu $2, $8, $9\n"
    "    bgtz $2, .Lead6ac_smaller\n"
    "    addiu $5, $5, -0x4\n"
    "    bgtz $3, .Lead6ac_next_word\n"
    "    nop\n"
    "    b .Lead6ac_done\n"
    "    ori $2, $0, 0x1\n"
    ".Lead6ac_smaller:\n"
    "    or $2, $0, $0\n"
    ".Lead6ac_done:\n"
    "    lq $9, 0x20($29)\n"
    "    lq $8, 0x10($29)\n"
    "    lq $3, 0x0($29)\n"
    "    jr $31\n"
    "    addiu $29, $29, 0x30\n"
);
