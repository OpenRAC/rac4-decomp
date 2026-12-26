#include "common.h"
#include "asm_func.h"

/*
 * f32 func_L02_0050F9B8(f32 bits): reads the argument register's bits as a
 * signed word, converts it and returns bits * 2^-23 - 127 (a fast log2).
 * Hand-written in the original: `cvt.s.w` works on $f12 directly and the
 * result comes from the accumulator pair adda.s/madd.s, which SN GCC never
 * emits; byte-identical to rac3-decomp's asm/handwritten/func_0038CB30.s.
 */
ASM_FUNC(func_L02_0050F9B8,
    "    cvt.s.w $f0, $f12\n"
    "    lui     $2, 0xC27E\n"
    "    mtc1    $2, $f1\n"
    "    lui     $2, 0x3400\n"
    "    mtc1    $2, $f2\n"
    "    adda.s  $f1, $f1\n"
    "    jr      $31\n"
    "    madd.s  $f0, $f0, $f2\n");
