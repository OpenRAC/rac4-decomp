/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* SIZE 820/840. Processes two 32-bit words through the initial permutation, 16 table rounds, and the inverse permutation. The loop uses a different register and table-load schedule.
 * Reproduce with tools/check_func.py --version pal func_L00_005329E8 on this file. */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_005329E8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_005329E8.c --diff. */
#include "common.h"

extern const u32 D_L00_004A1F98[8][64];

static inline u32 rotateAcrossWord(u32 word, u32 bits)
{
    return (word >> bits) | (word << (32 - bits));
}

static inline void swapBits(u32 *high, u32 *low, u32 amount, u32 mask)
{
    u32 bits = ((*high >> amount) ^ *low) & mask;
    *low ^= bits;
    *high ^= bits << amount;
}

static inline u32 transformRound(u32 word, const u32 *subkey)
{
    u32 even = word ^ subkey[0];
    u32 odd = rotateAcrossWord(word ^ subkey[1], 4);

    return D_L00_004A1F98[1][odd & 0x3F] ^
           D_L00_004A1F98[3][(odd >> 8) & 0x3F] ^
           D_L00_004A1F98[5][(odd >> 16) & 0x3F] ^
           D_L00_004A1F98[7][(odd >> 24) & 0x3F] ^
           D_L00_004A1F98[0][even & 0x3F] ^
           D_L00_004A1F98[2][(even >> 8) & 0x3F] ^
           D_L00_004A1F98[4][(even >> 16) & 0x3F] ^
           D_L00_004A1F98[6][(even >> 24) & 0x3F];
}

void func_L00_005329E8(const u32 *schedule, u32 *output, const u32 *input)
{
    u32 right = input[1];
    u32 left = input[0];
    u32 nextLeft;
    s32 i;

    swapBits(&right, &left, 4, 0x0F0F0F0F);
    swapBits(&left, &right, 16, 0x0000FFFF);
    swapBits(&right, &left, 2, 0x33333333);
    swapBits(&left, &right, 8, 0x00FF00FF);
    swapBits(&right, &left, 1, 0x55555555);
    nextLeft = rotateAcrossWord(right, 31);
    right = rotateAcrossWord(left, 31);
    left = nextLeft;

    for (i = 0; i < 32; i += 4, schedule += 4) {
        left ^= transformRound(right, schedule);
        right ^= transformRound(left, schedule + 2);
    }

    right = rotateAcrossWord(right, 1);
    left = rotateAcrossWord(left, 1);
    swapBits(&right, &left, 1, 0x55555555);
    swapBits(&left, &right, 8, 0x00FF00FF);
    swapBits(&right, &left, 2, 0x33333333);
    swapBits(&left, &right, 16, 0x0000FFFF);
    swapBits(&right, &left, 4, 0x0F0F0F0F);
    output[0] = left;
    output[1] = right;
}
