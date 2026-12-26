#include "asm_func.h"

/* Extract R, G and B as full words from the packed color at +0x3C.
 * PAL is frameless and immediately consumes an lwu with srl, using
 * $8..$11 for all four temporaries. No such dependent pair occurs in
 * 3,161 matched PAL C routines or in 336 SN GCC color-unpack trials.
 * OpenRAC/rac3-decomp marks func_003C6FB0 in src/frontbin/3C6FB0.c
 * as handwritten. Despite the size change, the unique matching callers
 * func_L00_005F1170 and func_L01_0044E7D8 (src/levels/shared/L01_0044E130.c)
 * both call this getter and repack the outputs with the high bit set.
 * The neighboring pair of wrappers calls the corresponding RGB setter. */
ASM_FUNC(func_004709A8,
    "    lwu $8, 0x3C($4)\n"
    "    srl $10, $8, 8\n"
    "    andi $9, $8, 0xFF\n"
    "    srl $11, $8, 16\n"
    "    sw $9, 0($5)\n"
    "    andi $10, $10, 0xFF\n"
    "    sw $10, 0($6)\n"
    "    andi $11, $11, 0xFF\n"
    "    jr $31\n"
    "    sw $11, 0($7)\n"
);
