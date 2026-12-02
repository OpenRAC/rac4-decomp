/* PAL SCES_532.85 draft.
 * SIZE 248/244 on the complete body, including the return delay slot.
 * Mode zero is valid. A negative remainder is masked so the shift follows
 * the R5900's five-bit shift-count semantics for every signed mode.
 * The compiler keeps the explicit mask as one extra instruction.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L41_00623FA8
 * nonmatching/pal/l41_battledome_tower/func_L41_00623FA8.c --diff. */
/* The current stock PAL catalogue comparison reports SIZE ours 248 / disc 240. */
#include "common.h"

typedef struct __attribute__((packed)) {
    s32 w[16];
} Block64;

extern Block64 D_0038D7A0;
extern s32 D_0021DE98;
extern u8 D_001F1488[];

/* Clears one bit, chosen from D_0021DE98, in each of 16 stride-12 slots. */
void func_L41_00623FA8(void) {
    Block64 local;
    s32 *word;
    s32 left;
    s32 n;
    s32 value;
    s32 twenty;
    s32 twelve;
    u32 one;

    local = D_0038D7A0;
    n = (s32)((u32)D_0021DE98 - 1);
    twenty = 20;
    twelve = 12;
    one = 1;
    word = local.w;
    left = 15;
    do {
        value = *word;
        word += 1;
        *(s32 *)(D_001F1488 + value * twelve) &= ~(one << ((n % twenty) & 31));
        left -= 1;
    } while (left >= 0);
}
