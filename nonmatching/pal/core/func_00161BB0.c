/* Not matched: PAL SCES_532.85.
 * BYTES 5/204 (5 words differ).
 * v0/v1 are swapped between the entry address (func_00161890) and the constant 0x800;
 * retail puts the entry in v1 and 0x800 in v0. Store order, an inline helper and -fno-opt-stack do not move it.
 * Reproduce: python3 tools/check_func.py --version pal func_00161BB0 nonmatching/pal/core/func_00161BB0.c --diff
 */
#include "common.h"

typedef struct {
    int f0;
    void *f4;
    void *f8;
    int fC;
    void *f10;
    int f14;
    int f18;
    u32 f1C;
    u32 f20;
    u8 pad24[0x30 - 0x24];
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
} Unk_002173B8;

extern void func_0011A518(void *, s32, s32);
extern int func_001269A0();
extern int func_00127AD0();
extern void func_00161890(void);

extern Unk_002173B8 D_00173BB8;
extern s32 D_00212738[];
extern u8 D_002128B0[];
extern s32 D_0022597F;
s32 D_0021E074 = 0;

/* One-time init: clears the thread stack buffer, creates and starts the thread, clears the state words. */
s32 func_00161BB0(void) {
    Type1 tp;
    s32 r;
    s32 i;

    if (D_0021E074 == 0) {
        func_0011A518(D_002128B0, 0, 0x800);

        tp.f4 = func_00161890;
        tp.fC = 0x800;
        tp.f8 = D_002128B0;
        tp.f10 = &D_0022597F;
        tp.f14 = 1;
        tp.f20 = 0;

        r = func_001269A0(&tp);
        D_00173BB8.f0 = r;
        if (r == -1) {
            return 0;
        }

        func_00127AD0(r, 0);

        for (i = 9; i >= 0; i--) {
            D_00212738[i] = 0;
        }

        D_0021E074 = 1;
    }
    return 1;
}
