#include "common.h"
#include "asm_func.h"

/* Step the random seed D_0021DC80 and return 15 bits of it (0 to 0x7FFF).
 * Hand-written: it loads the mask with trapping addi, which SN GCC never emits, and works only in $8 to $12.
 * rac3's func_0013D3E0 is the same routine and is assembly there (boot_elf/core/sound/snd_queue_command_2d.c). */
ASM_FUNC(func_00163408,
    "    lui $8, %hi(D_0021DC80)\n"
    "    lui $9, 0x33\n"
    "    addiu $8, $8, %lo(D_0021DC80)\n"
    "    addiu $9, $9, 0x43FD\n"
    "    lw $10, 0x0($8)\n"
    "    lui $11, 0x26\n"
    "    addi $12, $0, 0x7FFF\n"
    "    ori $11, $11, 0x9EC3\n"
    "    mult $10, $10, $9\n"
    "    addu $10, $10, $11\n"
    "    srl $2, $10, 16\n"
    "    sw $10, 0x0($8)\n"
    "    jr $31\n"
    "    and $2, $2, $12\n"
);
