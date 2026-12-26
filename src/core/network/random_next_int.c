#include "common.h"
#include "asm_func.h"

/* Step the random seed D_0021DC80 and return 31 bits of it.
 * Hand-written: it is func_00163408, the routine behind it, with another mask, and it works only in $8 to $12,
 * though $2 and $3 are free, which SN GCC hands out first.
 * rac3's func_0013D3E0 has the same body and is assembly there (boot_elf/core/sound/snd_queue_command_2d.c). */
ASM_FUNC(func_001633D0,
    "    lui $8, %hi(D_0021DC80)\n"
    "    lui $9, 0x33\n"
    "    addiu $8, $8, %lo(D_0021DC80)\n"
    "    addiu $9, $9, 0x43FD\n"
    "    lw $10, 0x0($8)\n"
    "    lui $11, 0x26\n"
    "    lui $12, 0x7FFF\n"
    "    ori $11, $11, 0x9EC3\n"
    "    mult $10, $10, $9\n"
    "    ori $12, $12, 0xFFFF\n"
    "    addu $10, $10, $11\n"
    "    sw $10, 0x0($8)\n"
    "    jr $31\n"
    "    and $2, $10, $12\n"
);
