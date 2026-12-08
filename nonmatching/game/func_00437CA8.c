/*
 * Native NTSC-U match; held for PAL binding verification. The PAL state
 * table D_002371F0 still lacks independent proof in main and Frontbin; the
 * NTSC-U bindings are verified.
 * Check: python3 tools/check_func.py --version us func_00437CA8 nonmatching/game/func_00437CA8.c --diff
 */
#include "common.h"

typedef struct PalObjectCallbackNode PalObjectCallbackNode;

extern PalObjectCallbackNode *D_0022121C;
extern void *D_002371F0[];
extern void func_00436C60(void *);
extern void func_004493E8(PalObjectCallbackNode **, void (*)(void *), void *);

void func_00437CA8(void)
{
    func_004493E8(&D_0022121C, func_00436C60, D_002371F0[0]);
}
