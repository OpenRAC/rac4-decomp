/* PAL near miss. MATCH, only with an inline assembly block for ordinary instructions.
 * Check: python3 tools/check_func.py --version pal func_0048F6C0 nonmatching/pal/game/func_0048F6C0.c --diff */
#include "common.h"
#include "vu0.h"

typedef union {
    vu0_q q;
    s32 w[4];
} Quad;

extern s32 func_0048F128(u16 id, Quad *src, s32 arg);

/*
 * The word in the w lane of a vector in memory, the integer form of vu0_lane_w.
 * The disc reads the id in that lane with `lw; andi 0xFFFF` in this function and in the accessor right behind it
 * (PAL func_0048F718, src/game/0048EC60.c). GCC folds a word load whose only use is that mask into `lhu`, and here it
 * would also put the ready `sq` between the two. The other PAL sites with a word load, an andi, shift or addiu of it into an
 * argument, a jal and a store in the slot (7 sites in 4 functions, frontend copies counted) all store that very result.
 * SN 2.95.3, tested 2026-12-25, only the read changed; differing words, A this function, B func_0048F718:
 *                               A     B
 *   this helper                 0     0
 *   the word & 0xFFFF          14  size
 *   a u16 field                 5  size
 *   a bit-field of 16 bits      5  size
 *   vu0_load_x               size     2
 */
static __inline__ s32 lane_w_word(const vu0_q *v) {
    s32 word;

    __asm__("lw %0, 12+%1" : "=r"(word) : "m"(*v));
    return word;
}

/* Copies src over dst, with a new last word looked up from the id that dst had there. */
void func_0048F6C0(Quad *dst, Quad *src) {
    s32 id = lane_w_word(&dst->q);
    s32 r;
    Quad tmp;

    *dst = *src;
    r = func_0048F128(id, src, 0);
    tmp = *dst;
    tmp.w[3] = r;
    *dst = tmp;
}
