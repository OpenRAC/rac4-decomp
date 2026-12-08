/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: SIZE ours 340 / disc 348.
 *
 * Stopped after five compiled variants. Best stock shape p2.c, SIZE 340/348. p2 separates the
 * shared-case control flow and disables sibling calls, making the final string copy an
 * ordinary call and matching the later CFG. p3, p4 and p5 still report 340 bytes. Retail emits
 * a separate branch-likely and extra jump for case 4, loads the fallback into v0 and preserves
 * the original a3 argument in s1. Candidate merges the case 3/4 loads and swaps s1/s2. Verify
 * callback ABI against the table providers before adopting a future raw match: the retained
 * draft still models the destination length as a pointer and its callback return as void,
 * whereas the known provider func_01E9ACB0 uses word-sized values and returns a status that
 * this caller ignores. ABI-cleaner p6.c also scores SIZE 340/348. It preserves the exact
 * caller's s32 destination and length arguments and passes all five words with the known
 * provider's actual s32 signature.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01E9AB50__pal nonmatching/pal/net/func_01E9AB50.c --diff
 */
#include "common.h"

typedef struct { s32 lo; s32 hi; s32 f8; s32 fC; } R_10;
typedef struct { s32 pad[10]; s32 f28; s32 f2C; s32 f30; } S2;
typedef struct { s32 f0; s32 f4; } S1;

extern void *func_0011A518(void *, s32, s32);
extern char *func_0011AFC8(char *, char *, s32);
extern R_10 *func_01E9AAC8(s32 key, R_10 *r);
extern R_10 *D_00165F80;
extern R_10 *D_00165F84;
extern R_10 *D_00165F88;

void func_01E9AB50__pal(s32 arg0, s32 arg1, S2 *arg2, S1 *arg3) {
    R_10 *r;
    s32 a0;
    s32 v0;

    r = NULL;
    a0 = 0;
    if (arg0 != 0 && arg1 != 0) {
        switch (arg2->f28) {
        case 3:
            goto lookup;
        case 4:
        lookup:
            v0 = arg3->f0;
            a0 = v0 != 0x12E ? v0 : arg3->f4;
            break;
        case 2:
            a0 = arg3->f0;
            break;
        }
        if (a0 != 0) {
            v0 = arg2->f30;
            if (v0 > 0) {
                if (v0 < 4) {
                    r = func_01E9AAC8(a0, D_00165F84);
                }
            }
        }
        a0 = arg2->f2C;
        if (a0 != 0) {
            r = func_01E9AAC8(a0, D_00165F80);
        }
        if (r == NULL) {
            r = func_01E9AAC8(arg2->f30, D_00165F88);
        }
        func_0011A518((void *)arg0, 0, arg1);
        if (r != NULL) {
            if (r->fC != 0) {
                ((s32 (*)(s32, s32, s32, s32, s32))r->fC)(arg0, arg1, r->f8, (s32)arg2, (s32)arg3);
            } else {
                func_0011AFC8((char *)arg0, (char *)r->f8, arg1);
            }
        }
    }
}
