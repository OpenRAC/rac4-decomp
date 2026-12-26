#include "asm_func.h"

/* Clear consecutive bits starting at $4, least significant bit first in each
 * byte. Trap before the store if a bit is already clear. The store in the
 * loop branch's delay slot also clears the last bit.
 * PAL uses trapping addi and add, which SN GCC does not emit here, and
 * opens no stack frame. OpenRAC/rac3-decomp marks the matching PAL twin
 * PAL's func_003C7880 as handwritten in src/frontbin/3C6FB0.c. */
ASM_FUNC(func_00470338,
    "    addi $2, $0, 1\n"
    "    lui $1, %hi(D_002640E0)\n"
    "    addiu $1, $1, %lo(D_002640E0)\n"
    "    addi $3, $0, -1\n"
    ".Lclear_bit:\n"
    "    andi $6, $4, 7\n"
    "    srl $7, $4, 3\n"
    "    add $7, $7, $1\n"
    "    sllv $6, $2, $6\n"
    "    lbu $8, 0($7)\n"
    "    xor $6, $6, $3\n"
    "    addi $4, $4, 1\n"
    "    addi $5, $5, -1\n"
    "    and $6, $8, $6\n"
    "    nop\n"
    "    beq $6, $8, .Lalready_clear\n"
    "    nop\n"
    "    bgtz $5, .Lclear_bit\n"
    "    sb $6, 0($7)\n"
    "    jr $31\n"
    "    nop\n"
    ".Lalready_clear:\n"
    "    teq $0, $0\n"
    "    nop\n"
    "    jr $31\n"
    "    nop\n"
);
