#include "common.h"
#include "asm_func.h"

/* Multiply two packed colours byte by byte, 0x80 being one.
 * Hand-written: SN GCC emits none of pmulth, pmfhl.sh and psrah, and the last pack fills the delay slot of the return.
 * rac3's func_L01_0040F598 is the same routine and is assembly there (levels/shared/L01_0040F598.c). */
ASM_FUNC(func_L13_005226C0,
    "    pextlb $4, $0, $4\n"
    "    pextlb $5, $0, $5\n"
    "    pmulth $3, $4, $5\n"
    "    pmfhl.sh $2\n"
    "    psrah $2, $2, 7\n"
    "    nop\n"
    "    jr $31\n"
    "    ppacb $2, $0, $2\n"
);
