#include "common.h"
#include "asm_func.h"

/* Step for steps 0 to 15: A = B + rol(A + block word + F + K, L), F = (B & C) | (~B & D). */
#define ROUND_F(A, B, C, D, W, K_HI, K_LO, L) \
    "    lw $3, " #W "($16)\n" \
    "    nor $9, $0, " #B "\n" \
    "    and $8, " #B ", " #C "\n" \
    "    and $9, $9, " #D "\n" \
    "    or $8, $9, $8\n" \
    "    lui $9, " #K_HI "\n" \
    "    addu " #A ", " #A ", $3\n" \
    "    ori $9, $9, " #K_LO "\n" \
    "    addu " #A ", " #A ", $8\n" \
    "    addu " #A ", " #A ", $9\n" \
    "    sll $8, " #A ", " #L "\n" \
    "    srl $9, " #A ", 32 - " #L "\n" \
    "    or " #A ", $8, $9\n" \
    "    addu " #A ", " #A ", " #B "\n"

/* Step for steps 16 to 31: the same with F = (B & D) | (C & ~D). */
#define ROUND_G(A, B, C, D, W, K_HI, K_LO, L) \
    "    lw $3, " #W "($16)\n" \
    "    nor $9, $0, " #D "\n" \
    "    and $8, " #B ", " #D "\n" \
    "    and $9, $9, " #C "\n" \
    "    or $8, $9, $8\n" \
    "    lui $9, " #K_HI "\n" \
    "    addu " #A ", " #A ", $3\n" \
    "    ori $9, $9, " #K_LO "\n" \
    "    addu " #A ", " #A ", $8\n" \
    "    addu " #A ", " #A ", $9\n" \
    "    sll $8, " #A ", " #L "\n" \
    "    srl $9, " #A ", 32 - " #L "\n" \
    "    or " #A ", $8, $9\n" \
    "    addu " #A ", " #A ", " #B "\n"

/* Step for steps 32 to 47: the same with F = B ^ C ^ D. */
#define ROUND_H(A, B, C, D, W, K_HI, K_LO, L) \
    "    lw $3, " #W "($16)\n" \
    "    xor $8, " #B ", " #C "\n" \
    "    lui $9, " #K_HI "\n" \
    "    xor $8, $8, " #D "\n" \
    "    addu " #A ", " #A ", $3\n" \
    "    ori $9, $9, " #K_LO "\n" \
    "    addu " #A ", " #A ", $8\n" \
    "    addu " #A ", " #A ", $9\n" \
    "    sll $8, " #A ", " #L "\n" \
    "    srl $9, " #A ", 32 - " #L "\n" \
    "    or " #A ", $8, $9\n" \
    "    addu " #A ", " #A ", " #B "\n"

/* Step for steps 48 to 63: the same with F = C ^ (B | ~D). */
#define ROUND_I(A, B, C, D, W, K_HI, K_LO, L) \
    "    lw $3, " #W "($16)\n" \
    "    nor $8, $0, " #D "\n" \
    "    lui $9, " #K_HI "\n" \
    "    or $8, $8, " #B "\n" \
    "    ori $9, $9, " #K_LO "\n" \
    "    xor $8, $8, " #C "\n" \
    "    addu " #A ", " #A ", $3\n" \
    "    addu $8, $8, $9\n" \
    "    addu " #A ", " #A ", $8\n" \
    "    sll $8, " #A ", " #L "\n" \
    "    srl $9, " #A ", 32 - " #L "\n" \
    "    or " #A ", $8, $9\n" \
    "    addu " #A ", " #A ", " #B "\n"

/* MD5 compression: mixes the 64-byte block at offset 0x18 of the context into its four state words.
 * Hand-written: it calls nothing, yet keeps its values in $16 to $20 and saves all five while $5 to $7 and $10 to $15
 * stay free, it starts with a pref, and all sixteen steps of a kind have one order of instructions. */
ASM_FUNC(func_01EB1E90,
    "    addiu $29, $29, -0x50\n"
    "    sq $20, 0x40($29)\n"
    "    sq $19, 0x30($29)\n"
    "    sq $18, 0x20($29)\n"
    "    sq $17, 0x10($29)\n"
    "    sq $16, 0x0($29)\n"
    "    lw $17, 0x0($4)\n"
    "    lw $18, 0x4($4)\n"
    "    lw $19, 0x8($4)\n"
    "    lw $20, 0xC($4)\n"
    "    addiu $16, $4, 0x18\n"
    "    pref 0x00, 0x0($16)\n"
    ROUND_F($17, $18, $19, $20, 0, 0xD76A, 0xA478, 7)
    ROUND_F($20, $17, $18, $19, 4, 0xE8C7, 0xB756, 12)
    ROUND_F($19, $20, $17, $18, 8, 0x2420, 0x70DB, 17)
    ROUND_F($18, $19, $20, $17, 12, 0xC1BD, 0xCEEE, 22)
    ROUND_F($17, $18, $19, $20, 16, 0xF57C, 0xFAF, 7)
    ROUND_F($20, $17, $18, $19, 20, 0x4787, 0xC62A, 12)
    ROUND_F($19, $20, $17, $18, 24, 0xA830, 0x4613, 17)
    ROUND_F($18, $19, $20, $17, 28, 0xFD46, 0x9501, 22)
    ROUND_F($17, $18, $19, $20, 32, 0x6980, 0x98D8, 7)
    ROUND_F($20, $17, $18, $19, 36, 0x8B44, 0xF7AF, 12)
    ROUND_F($19, $20, $17, $18, 40, 0xFFFF, 0x5BB1, 17)
    ROUND_F($18, $19, $20, $17, 44, 0x895C, 0xD7BE, 22)
    ROUND_F($17, $18, $19, $20, 48, 0x6B90, 0x1122, 7)
    ROUND_F($20, $17, $18, $19, 52, 0xFD98, 0x7193, 12)
    ROUND_F($19, $20, $17, $18, 56, 0xA679, 0x438E, 17)
    ROUND_F($18, $19, $20, $17, 60, 0x49B4, 0x821, 22)
    ROUND_G($17, $18, $19, $20, 4, 0xF61E, 0x2562, 5)
    ROUND_G($20, $17, $18, $19, 24, 0xC040, 0xB340, 9)
    ROUND_G($19, $20, $17, $18, 44, 0x265E, 0x5A51, 14)
    ROUND_G($18, $19, $20, $17, 0, 0xE9B6, 0xC7AA, 20)
    ROUND_G($17, $18, $19, $20, 20, 0xD62F, 0x105D, 5)
    ROUND_G($20, $17, $18, $19, 40, 0x244, 0x1453, 9)
    ROUND_G($19, $20, $17, $18, 60, 0xD8A1, 0xE681, 14)
    ROUND_G($18, $19, $20, $17, 16, 0xE7D3, 0xFBC8, 20)
    ROUND_G($17, $18, $19, $20, 36, 0x21E1, 0xCDE6, 5)
    ROUND_G($20, $17, $18, $19, 56, 0xC337, 0x7D6, 9)
    ROUND_G($19, $20, $17, $18, 12, 0xF4D5, 0xD87, 14)
    ROUND_G($18, $19, $20, $17, 32, 0x455A, 0x14ED, 20)
    ROUND_G($17, $18, $19, $20, 52, 0xA9E3, 0xE905, 5)
    ROUND_G($20, $17, $18, $19, 8, 0xFCEF, 0xA3F8, 9)
    ROUND_G($19, $20, $17, $18, 28, 0x676F, 0x2D9, 14)
    ROUND_G($18, $19, $20, $17, 48, 0x8D2A, 0x4C8A, 20)
    ROUND_H($17, $18, $19, $20, 20, 0xFFFA, 0x3942, 4)
    ROUND_H($20, $17, $18, $19, 32, 0x8771, 0xF681, 11)
    ROUND_H($19, $20, $17, $18, 44, 0x6D9D, 0x6122, 16)
    ROUND_H($18, $19, $20, $17, 56, 0xFDE5, 0x380C, 23)
    ROUND_H($17, $18, $19, $20, 4, 0xA4BE, 0xEA44, 4)
    ROUND_H($20, $17, $18, $19, 16, 0x4BDE, 0xCFA9, 11)
    ROUND_H($19, $20, $17, $18, 28, 0xF6BB, 0x4B60, 16)
    ROUND_H($18, $19, $20, $17, 40, 0xBEBF, 0xBC70, 23)
    ROUND_H($17, $18, $19, $20, 52, 0x289B, 0x7EC6, 4)
    ROUND_H($20, $17, $18, $19, 0, 0xEAA1, 0x27FA, 11)
    ROUND_H($19, $20, $17, $18, 12, 0xD4EF, 0x3085, 16)
    ROUND_H($18, $19, $20, $17, 24, 0x488, 0x1D05, 23)
    ROUND_H($17, $18, $19, $20, 36, 0xD9D4, 0xD039, 4)
    ROUND_H($20, $17, $18, $19, 48, 0xE6DB, 0x99E5, 11)
    ROUND_H($19, $20, $17, $18, 60, 0x1FA2, 0x7CF8, 16)
    ROUND_H($18, $19, $20, $17, 8, 0xC4AC, 0x5665, 23)
    ROUND_I($17, $18, $19, $20, 0, 0xF429, 0x2244, 6)
    ROUND_I($20, $17, $18, $19, 28, 0x432A, 0xFF97, 10)
    ROUND_I($19, $20, $17, $18, 56, 0xAB94, 0x23A7, 15)
    ROUND_I($18, $19, $20, $17, 20, 0xFC93, 0xA039, 21)
    ROUND_I($17, $18, $19, $20, 48, 0x655B, 0x59C3, 6)
    ROUND_I($20, $17, $18, $19, 12, 0x8F0C, 0xCC92, 10)
    ROUND_I($19, $20, $17, $18, 40, 0xFFEF, 0xF47D, 15)
    ROUND_I($18, $19, $20, $17, 4, 0x8584, 0x5DD1, 21)
    ROUND_I($17, $18, $19, $20, 32, 0x6FA8, 0x7E4F, 6)
    ROUND_I($20, $17, $18, $19, 60, 0xFE2C, 0xE6E0, 10)
    ROUND_I($19, $20, $17, $18, 24, 0xA301, 0x4314, 15)
    ROUND_I($18, $19, $20, $17, 52, 0x4E08, 0x11A1, 21)
    ROUND_I($17, $18, $19, $20, 16, 0xF753, 0x7E82, 6)
    ROUND_I($20, $17, $18, $19, 44, 0xBD3A, 0xF235, 10)
    ROUND_I($19, $20, $17, $18, 8, 0x2AD7, 0xD2BB, 15)
    ROUND_I($18, $19, $20, $17, 36, 0xEB86, 0xD391, 21)
    "    lw $16, 0x0($4)\n"
    "    addu $16, $16, $17\n"
    "    lw $17, 0x4($4)\n"
    "    addu $17, $17, $18\n"
    "    lw $18, 0x8($4)\n"
    "    addu $18, $18, $19\n"
    "    lw $19, 0xC($4)\n"
    "    addu $19, $19, $20\n"
    "    sw $16, 0x0($4)\n"
    "    sw $17, 0x4($4)\n"
    "    sw $18, 0x8($4)\n"
    "    sw $19, 0xC($4)\n"
    "    lq $16, 0x0($29)\n"
    "    lq $17, 0x10($29)\n"
    "    lq $18, 0x20($29)\n"
    "    lq $19, 0x30($29)\n"
    "    lq $20, 0x40($29)\n"
    "    addiu $29, $29, 0x50\n"
    "    jr $31\n"
    "    nop\n"
);
