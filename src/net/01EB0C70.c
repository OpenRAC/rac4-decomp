#include "common.h"
#include "asm_func.h"

/* Turn round the bytes of each word in the $5 bytes at $4, eight at a time (the hash functions' block words).
 * Hand-written: it works only in $8, though $2, $3, $6 and $7 are free, which the compiler of this library hands out
 * first (func_01EAE230), and leaves the delay slots of the loop and of the return empty although the pointer's step
 * stands right in front of the branch. pextlb, prevh and ppacb on 64-bit halves are nothing SN GCC emits either. */
ASM_FUNC(func_01EB0C70,
    ".L01EB0C70_next:\n"
    "    ld $8, 0x0($4)\n"
    "    pextlb $8, $0, $8\n"
    "    prevh $8, $8\n"
    "    ppacb $8, $8, $8\n"
    "    sd $8, 0x0($4)\n"
    "    addiu $5, $5, -0x8\n"
    "    addiu $4, $4, 0x8\n"
    "    bgtz $5, .L01EB0C70_next\n"
    "    nop\n"
    "    jr $31\n"
    "    nop\n"
);
