#include "common.h"
#include "asm_func.h"

/* Store the word $5 at the address $4, which may lie in memory that only the kernel can write. It turns interrupts off if
 * they are on, goes into kernel mode for the store, and comes back with eret: Status takes up its old interrupt bit,
 * ERL and user mode, and ErrorEPC is the return address.
 * Hand-written: mtc0 on Status and ErrorEPC and an eret in place of the return, with a jr behind it that nothing reaches. */
ASM_FUNC(func_0012DB90,
    "    mfc0 $3, $12\n"
    "    lui $2, 0x1\n"
    "    and $3, $3, $2\n"
    "    beq $3, $0, .L0012DB90_store\n"
    "    lui $6, 0x1\n"
    "    nop\n"
    ".L0012DB90_disable:\n"
    "    di\n"
    "    sync.p\n"
    "    mfc0 $2, $12\n"
    "    and $2, $2, $6\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    bne $2, $0, .L0012DB90_disable\n"
    "    nop\n"
    ".L0012DB90_store:\n"
    "    mfc0 $2, $12\n"
    "    sync.p\n"
    "    ori $2, $2, 0x6\n"
    "    xori $2, $2, 0x2\n"
    "    or $2, $2, $3\n"
    "    mtc0 $2, $12\n"
    "    sync.p\n"
    "    sw $5, 0x0($4)\n"
    "    mtc0 $31, $30\n"
    "    sync.p\n"
    "    eret\n"
    "    jr $31\n"
    "    nop\n"
);
