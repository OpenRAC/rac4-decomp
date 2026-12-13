/* PAL SCES_532.85 near miss. BYTES 0/212 after relocation masking. Link unverified.
 * The weak GP definitions have no unique .sdata placement. The adjacent stores still need a shared object layout.
 * Reproduce with python3 tools/check_func.py --version pal func_001619D0 nonmatching/pal/core/func_001619D0.c --diff
 */
#include "common.h"

extern void * func_0011A518(void *p, s32 a, s32 b);
extern void func_001631D8(void);
extern s32 D_00212710[10];
extern u8 D_0021B2D0[];
extern u8 D_002130B0[];
extern s32 D_0021E09C;
s32 D_0021E088 __attribute__((weak)) = 0;
s32 D_0021E08C __attribute__((weak)) = 0;
s32 D_0021E07C __attribute__((weak)) = 0;
s32 D_0021E080 __attribute__((weak)) = 0;
s32 D_0021E084 __attribute__((weak)) = 0;
s32 D_0021E078 __attribute__((weak)) = 0;
s32 D_0021E058 __attribute__((weak)) = 0;

/* Clears the 10-entry table to -1 and the 16 x 0x780 buffers, then resets the gp scalars. */
void func_001619D0(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        D_00212710[i] = -1;
    }
    func_001631D8();
    func_0011A518(D_0021B2D0, 0, 0x780);
    (&D_0021E09C)[1] = 6;
    D_0021E088 = 0;
    D_0021E08C = 0;
    D_0021E07C = 0;
    D_0021E080 = 0;
    for (i = 0; i < 16; i++) {
        func_0011A518(D_002130B0 + i * 0x780, 0, 0x780);
    }
    D_0021E084 = 0x140;
    D_0021E078 = 0x780;
    D_0021E058 = 0;
    (&D_0021E058)[1] = 0;
}
