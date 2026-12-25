#include "common.h"
#include "asm_func.h"

/* Round step for rounds 0 to 19: E += ((C ^ D) & B ^ D) + 0x5A827999 + block word + rol(A, 5); B = rol(B, 30). */
#define CH(A, B, C, D, E, W) \
    "    lw $3, " #W "($16)\n" \
    "    lui $9, 0x5A82\n" \
    "    xor $8, " #C ", " #D "\n" \
    "    ori $9, $9, 0x7999\n" \
    "    and $8, $8, " #B "\n" \
    "    addu " #E ", " #E ", $9\n" \
    "    sll $9, " #B ", 30\n" \
    "    srl " #B ", " #B ", 2\n" \
    "    xor $8, $8, " #D "\n" \
    "    or " #B ", " #B ", $9\n" \
    "    addu " #E ", " #E ", $8\n" \
    "    srl $9, " #A ", 27\n" \
    "    sll $8, " #A ", 5\n" \
    "    addu " #E ", " #E ", $3\n" \
    "    or $8, $8, $9\n" \
    "    addu " #E ", " #E ", $8\n"

/* Round step for rounds 20 to 39 and 60 to 79: the same with B ^ C ^ D and its own constant. */
#define PARITY(A, B, C, D, E, W, K_HI, K_LO) \
    "    lw $3, " #W "($16)\n" \
    "    lui $9, " #K_HI "\n" \
    "    xor $8, " #C ", " #D "\n" \
    "    ori $9, $9, " #K_LO "\n" \
    "    xor $8, $8, " #B "\n" \
    "    addu " #E ", " #E ", $9\n" \
    "    sll $9, " #B ", 30\n" \
    "    srl " #B ", " #B ", 2\n" \
    "    addu " #E ", " #E ", $8\n" \
    "    or " #B ", " #B ", $9\n" \
    "    srl $9, " #A ", 27\n" \
    "    sll $8, " #A ", 5\n" \
    "    addu " #E ", " #E ", $3\n" \
    "    or $8, $8, $9\n" \
    "    addu " #E ", " #E ", $8\n"

/* Round step for rounds 40 to 59: the same with (B | C) & D | B & C and 0x8F1BBCDC. */
#define MAJ(A, B, C, D, E, W) \
    "    lw $3, " #W "($16)\n" \
    "    lui $9, 0x8F1B\n" \
    "    or $8, " #B ", " #C "\n" \
    "    ori $9, $9, 0xBCDC\n" \
    "    and $8, $8, " #D "\n" \
    "    addu " #E ", " #E ", $9\n" \
    "    and $9, " #B ", " #C "\n" \
    "    addu " #E ", " #E ", $3\n" \
    "    or $8, $8, $9\n" \
    "    sll $10, " #B ", 30\n" \
    "    addu " #E ", " #E ", $8\n" \
    "    srl $9, " #A ", 27\n" \
    "    sll $8, " #A ", 5\n" \
    "    srl " #B ", " #B ", 2\n" \
    "    or $8, $8, $9\n" \
    "    or " #B ", " #B ", $10\n" \
    "    addu " #E ", " #E ", $8\n"

/* Replaces one block word by rol(W0 ^ W2 ^ W8 ^ W13, 1). */
#define EXPAND(W0, W2, W8, W13) \
    "    lw $8, " #W0 "($16)\n" \
    "    lw $9, " #W2 "($16)\n" \
    "    lw $10, " #W8 "($16)\n" \
    "    xor $8, $8, $9\n" \
    "    lw $11, " #W13 "($16)\n" \
    "    xor $8, $8, $10\n" \
    "    xor $8, $8, $11\n" \
    "    srl $9, $8, 31\n" \
    "    sll $8, $8, 1\n" \
    "    or $8, $8, $9\n" \
    "    sw $8, " #W0 "($16)\n"

/* Replaces all sixteen block words in place, for the next sixteen rounds. */
#define EXPAND_ALL \
    EXPAND(0, 8, 32, 52) \
    EXPAND(4, 12, 36, 56) \
    EXPAND(8, 16, 40, 60) \
    EXPAND(12, 20, 44, 0) \
    EXPAND(16, 24, 48, 4) \
    EXPAND(20, 28, 52, 8) \
    EXPAND(24, 32, 56, 12) \
    EXPAND(28, 36, 60, 16) \
    EXPAND(32, 40, 0, 20) \
    EXPAND(36, 44, 4, 24) \
    EXPAND(40, 48, 8, 28) \
    EXPAND(44, 52, 12, 32) \
    EXPAND(48, 56, 16, 36) \
    EXPAND(52, 60, 20, 40) \
    EXPAND(56, 0, 24, 44) \
    EXPAND(60, 4, 28, 48)

/* void func_01EAED20(u8 *ctx): SHA-1 compression of the 16-word block at ctx into the five words at ctx + 0x40.
 * Hand-written in the original: every round of a kind has the same instruction order and builds its constant again
 * with lui/ori, the working variables sit in saved registers $17 to $21 of a function that calls nothing while $2,
 * $5 to $7, $12 to $15, $24 and $25 are never used, and the argument is copied with `or`, not the `daddu` of the
 * compiled functions beside it. SN GCC keeps the constants in registers and mixes the rounds. The two byte-order
 * helpers it is used with (func_01EB0C70, func_01EB0CA0) are quadword (MMI) assembly right behind it. */
ASM_FUNC(func_01EAED20,
    "    addiu $29, $29, -0x60\n"
    "    sq $16, 0x0($29)\n"
    "    sq $17, 0x10($29)\n"
    "    sq $18, 0x20($29)\n"
    "    sq $19, 0x30($29)\n"
    "    sq $20, 0x40($29)\n"
    "    sq $21, 0x50($29)\n"
    "    or $16, $4, $0\n"
    "    addiu $4, $4, 0x40\n"
    "    lw $17, 0x0($4)\n"
    "    lw $18, 0x4($4)\n"
    "    lw $19, 0x8($4)\n"
    "    lw $20, 0xC($4)\n"
    "    lw $21, 0x10($4)\n"
    CH($17, $18, $19, $20, $21, 0)
    CH($21, $17, $18, $19, $20, 4)
    CH($20, $21, $17, $18, $19, 8)
    CH($19, $20, $21, $17, $18, 12)
    CH($18, $19, $20, $21, $17, 16)
    CH($17, $18, $19, $20, $21, 20)
    CH($21, $17, $18, $19, $20, 24)
    CH($20, $21, $17, $18, $19, 28)
    CH($19, $20, $21, $17, $18, 32)
    CH($18, $19, $20, $21, $17, 36)
    CH($17, $18, $19, $20, $21, 40)
    CH($21, $17, $18, $19, $20, 44)
    CH($20, $21, $17, $18, $19, 48)
    CH($19, $20, $21, $17, $18, 52)
    CH($18, $19, $20, $21, $17, 56)
    CH($17, $18, $19, $20, $21, 60)
    EXPAND_ALL
    CH($21, $17, $18, $19, $20, 0)
    CH($20, $21, $17, $18, $19, 4)
    CH($19, $20, $21, $17, $18, 8)
    CH($18, $19, $20, $21, $17, 12)
    PARITY($17, $18, $19, $20, $21, 16, 0x6ED9, 0xEBA1)
    PARITY($21, $17, $18, $19, $20, 20, 0x6ED9, 0xEBA1)
    PARITY($20, $21, $17, $18, $19, 24, 0x6ED9, 0xEBA1)
    PARITY($19, $20, $21, $17, $18, 28, 0x6ED9, 0xEBA1)
    PARITY($18, $19, $20, $21, $17, 32, 0x6ED9, 0xEBA1)
    PARITY($17, $18, $19, $20, $21, 36, 0x6ED9, 0xEBA1)
    PARITY($21, $17, $18, $19, $20, 40, 0x6ED9, 0xEBA1)
    PARITY($20, $21, $17, $18, $19, 44, 0x6ED9, 0xEBA1)
    PARITY($19, $20, $21, $17, $18, 48, 0x6ED9, 0xEBA1)
    PARITY($18, $19, $20, $21, $17, 52, 0x6ED9, 0xEBA1)
    PARITY($17, $18, $19, $20, $21, 56, 0x6ED9, 0xEBA1)
    PARITY($21, $17, $18, $19, $20, 60, 0x6ED9, 0xEBA1)
    EXPAND_ALL
    PARITY($20, $21, $17, $18, $19, 0, 0x6ED9, 0xEBA1)
    PARITY($19, $20, $21, $17, $18, 4, 0x6ED9, 0xEBA1)
    PARITY($18, $19, $20, $21, $17, 8, 0x6ED9, 0xEBA1)
    PARITY($17, $18, $19, $20, $21, 12, 0x6ED9, 0xEBA1)
    PARITY($21, $17, $18, $19, $20, 16, 0x6ED9, 0xEBA1)
    PARITY($20, $21, $17, $18, $19, 20, 0x6ED9, 0xEBA1)
    PARITY($19, $20, $21, $17, $18, 24, 0x6ED9, 0xEBA1)
    PARITY($18, $19, $20, $21, $17, 28, 0x6ED9, 0xEBA1)
    MAJ($17, $18, $19, $20, $21, 32)
    MAJ($21, $17, $18, $19, $20, 36)
    MAJ($20, $21, $17, $18, $19, 40)
    MAJ($19, $20, $21, $17, $18, 44)
    MAJ($18, $19, $20, $21, $17, 48)
    MAJ($17, $18, $19, $20, $21, 52)
    MAJ($21, $17, $18, $19, $20, 56)
    MAJ($20, $21, $17, $18, $19, 60)
    EXPAND_ALL
    MAJ($19, $20, $21, $17, $18, 0)
    MAJ($18, $19, $20, $21, $17, 4)
    MAJ($17, $18, $19, $20, $21, 8)
    MAJ($21, $17, $18, $19, $20, 12)
    MAJ($20, $21, $17, $18, $19, 16)
    MAJ($19, $20, $21, $17, $18, 20)
    MAJ($18, $19, $20, $21, $17, 24)
    MAJ($17, $18, $19, $20, $21, 28)
    MAJ($21, $17, $18, $19, $20, 32)
    MAJ($20, $21, $17, $18, $19, 36)
    MAJ($19, $20, $21, $17, $18, 40)
    MAJ($18, $19, $20, $21, $17, 44)
    PARITY($17, $18, $19, $20, $21, 48, 0xCA62, 0xC1D6)
    PARITY($21, $17, $18, $19, $20, 52, 0xCA62, 0xC1D6)
    PARITY($20, $21, $17, $18, $19, 56, 0xCA62, 0xC1D6)
    PARITY($19, $20, $21, $17, $18, 60, 0xCA62, 0xC1D6)
    EXPAND_ALL
    PARITY($18, $19, $20, $21, $17, 0, 0xCA62, 0xC1D6)
    PARITY($17, $18, $19, $20, $21, 4, 0xCA62, 0xC1D6)
    PARITY($21, $17, $18, $19, $20, 8, 0xCA62, 0xC1D6)
    PARITY($20, $21, $17, $18, $19, 12, 0xCA62, 0xC1D6)
    PARITY($19, $20, $21, $17, $18, 16, 0xCA62, 0xC1D6)
    PARITY($18, $19, $20, $21, $17, 20, 0xCA62, 0xC1D6)
    PARITY($17, $18, $19, $20, $21, 24, 0xCA62, 0xC1D6)
    PARITY($21, $17, $18, $19, $20, 28, 0xCA62, 0xC1D6)
    PARITY($20, $21, $17, $18, $19, 32, 0xCA62, 0xC1D6)
    PARITY($19, $20, $21, $17, $18, 36, 0xCA62, 0xC1D6)
    PARITY($18, $19, $20, $21, $17, 40, 0xCA62, 0xC1D6)
    PARITY($17, $18, $19, $20, $21, 44, 0xCA62, 0xC1D6)
    PARITY($21, $17, $18, $19, $20, 48, 0xCA62, 0xC1D6)
    PARITY($20, $21, $17, $18, $19, 52, 0xCA62, 0xC1D6)
    PARITY($19, $20, $21, $17, $18, 56, 0xCA62, 0xC1D6)
    PARITY($18, $19, $20, $21, $17, 60, 0xCA62, 0xC1D6)
    "    lw $8, 0x0($4)\n"
    "    addu $17, $17, $8\n"
    "    sw $17, 0x0($4)\n"
    "    lw $8, 0x4($4)\n"
    "    addu $18, $18, $8\n"
    "    sw $18, 0x4($4)\n"
    "    lw $8, 0x8($4)\n"
    "    addu $19, $19, $8\n"
    "    sw $19, 0x8($4)\n"
    "    lw $8, 0xC($4)\n"
    "    addu $20, $20, $8\n"
    "    sw $20, 0xC($4)\n"
    "    lw $8, 0x10($4)\n"
    "    addu $21, $21, $8\n"
    "    sw $21, 0x10($4)\n"
    "    lq $21, 0x50($29)\n"
    "    lq $20, 0x40($29)\n"
    "    lq $19, 0x30($29)\n"
    "    lq $18, 0x20($29)\n"
    "    lq $17, 0x10($29)\n"
    "    lq $16, 0x0($29)\n"
    "    addiu $29, $29, 0x60\n"
    "    jr $31\n"
    "    nop\n"
);
