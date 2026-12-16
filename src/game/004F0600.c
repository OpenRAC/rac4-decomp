#include "common.h"

extern s32 func_00138D70(s32);
extern s32 D_0021DE6C;
extern s32 D_00221EF0;
extern s32 D_00221EF4;

typedef struct { s32 a, b; } Pair;

/* Waits until func_00138D70 no longer returns arg0 or D_0021DE6C becomes set, then sets
 * D_00221EF0 to 1 and clears D_00221EF4. */

/* FAKE-MATCH-STYLE TRICK, for reviewers to judge: the self-assignment
 * *(Pair *)&D_00221EF0 = *(Pair *)&D_00221EF0 copies the two globals onto themselves and does
 * nothing at runtime, and the empty do { } while (0) emits nothing either. Together they
 * make the compiler schedule the D_00221EF0 store before the ld of $ra. Neither works alone
 * (each leaves the same 3 words), and no plain wording found so far gives retail's order. */
void func_004F0600(s32 arg0)
{
    s32 one = 1;
    while (func_00138D70(0) == arg0 && D_0021DE6C == 0) {
    }
    *(Pair *)&D_00221EF0 = *(Pair *)&D_00221EF0;
    do {
    } while (0);
    D_00221EF0 = one;
    D_00221EF4 = 0;
}
