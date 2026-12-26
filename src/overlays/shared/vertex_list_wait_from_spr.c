#include "common.h"
#include "asm_func.h"

/* Wait for the DMA channel whose registers are 0x3000 below $4, then set $31 to the scratchpad again.
 * Hand-written: it polls in $1 and returns with $31 as a data register, which no compiled code does.
 * rac3's func_003DAD64 is the same routine and is assembly there (frontbin/ui/upload_frame_moby_textures.c). */
ASM_FUNC(func_L00_00672B20,
    ".LL00_00672B20_wait:\n"
    "    lw $1, -0x3000($4)\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    andi $1, $1, 0x100\n"
    "    nop\n"
    "    bne $1, $0, .LL00_00672B20_wait\n"
    "    nop\n"
    "    jr $31\n"
    "    lui $31, 0x7000\n"
);
