#include "common.h"
#include "asm_func.h"

/* MPEG motion compensation, luma, whole pixels: 16 bytes a row, widened to halfwords.
 * $4 = arguments: destination, byte shift of the source, rows of the first and of the second field, line step and
 * two source pointers (the left and the right quadword).
 * Hand-written: it counts rows with trapping addi, which SN GCC never emits, and is built from qfsrv, mtsab and the
 * packed instructions, with no frame.
 * rac3's func_00132EC8 (boot_elf/core/mpeg/mpeg_mc_chroma_copy.c) is the same routine and is assembly there. */
ASM_FUNC(func_0013F408,
    "    lw $14, 0x0($4)\n"
    "    lw $5, 0x14($4)\n"
    "    lw $6, 0x18($4)\n"
    "    lw $12, 0x10($4)\n"
    "    lw $8, 0x4($4)\n"
    "    lw $7, 0x8($4)\n"
    "    mtsab $8, 0x0\n"
    "    sll $11, $12, 1\n"
    "    addiu $15, $0, -0x1\n"
    ".L0013F408_next_row:\n"
    "    lq $8, 0x0($5)\n"
    "    lq $9, 0x0($6)\n"
    "    addi $7, $7, -0x1\n"
    "    addu $5, $5, $12\n"
    "    addu $6, $6, $12\n"
    "    qfsrv $10, $9, $8\n"
    "    pextlb $8, $0, $10\n"
    "    pextub $9, $0, $10\n"
    "    sq $8, 0x0($14)\n"
    "    sq $9, 0x10($14)\n"
    "    bgtz $7, .L0013F408_next_row\n"
    "    addu $14, $14, $11\n"
    "    addiu $5, $5, 0x80\n"
    "    addiu $6, $6, 0x80\n"
    "    lw $7, 0xC($4)\n"
    "    and $10, $15, $7\n"
    "    bne $10, $0, .L0013F408_next_row\n"
    "    daddu $15, $0, $0\n"
    "    jr $31\n"
    "    nop\n"
);
