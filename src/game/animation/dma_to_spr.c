#include "asm_func.h"

/* Start a memory-to-scratchpad DMA transfer (channel 9, 0x1000D400). Set the
 * scratchpad offset from $6, quadword count from $5 and source from $4. The return
 * delay slot starts the channel. The caller waits in func_00469880.
 * PAL has no compiler frame. SN GCC does not keep the channel base in
 * $1 across these stores and issue the start through it on return.
 * OpenRAC/rac3-decomp marks the enclosing PAL's func_003A01C0 in
 * src/frontbin/3A0180.c as handwritten. Its first routine also matches
 * the separate 32-byte PAL level entry PAL's func_L01_00436940. */
ASM_FUNC(func_004697C0,
    "    lui $1, %hi(D_10000400)\n"
    "    ori $1, $1, %lo(D_10000400 + 0xD000)\n"
    "    sw $6, 0x80($1)\n"
    "    sw $5, 0x20($1)\n"
    "    sw $4, 0x10($1)\n"
    "    ori $2, $0, 0x100\n"
    "    jr $31\n"
    "    sw $2, 0($1)\n"
);
