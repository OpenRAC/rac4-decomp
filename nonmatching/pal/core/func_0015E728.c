/* Not matched: PAL SCES_532.85.
 * BYTES 8/144 (8 words differ).
 * Only the loop clearing D_01F31380[9..0].f4 differs: retail keeps the counter in $v0 and the
 * pointer in $v1, ours swaps them (allocator tie, as the US twin nonmatching/core/func_0015E718.c).
 * Reproduce: python3 tools/check_func.py --version pal func_0015E728 nonmatching/pal/core/func_0015E728.c --diff
 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad[0xAD0 - 0x8];
} Type1;

typedef struct {
    u8 pad0[0x195];
    u8 f195;
    u8 pad1[0x258 - 0x196];
    s32 f258;
    u8 pad2[0x484 - 0x25C];
    s32 f484;
    s32 f488;
    s32 f48C;
    u8 pad3[0x640 - 0x490];
    s32 f640;
} Type2;

extern void func_0011A518(void *, s32, s32);
extern u8 func_0015C770(void);
extern Type2 D_001721E0;
extern Type1 D_01F31380[];
extern u8 D_00212570[];
void *D_0021E070__pal = 0;
s32 D_0021E078__pal = 0;
s32 D_0021E074__pal = 0;

/* Resets state: gp globals, the 0x1C4-byte buffer at D_00212570 and f4 of 10 records. */
void func_0015E728(void) {
    s32 i;

    if (func_0015C770() == 0) {
        D_0021E070__pal = 0;
        D_001721E0.f258 = 0;
        D_0021E078__pal = 0;
    }
    func_0011A518(D_00212570, 0, 0x1C4);
    for (i = 9; i >= 0; i--) {
        D_01F31380[i].f4 = 0;
    }
    D_0021E074__pal = 0;
    D_001721E0.f48C = 0;
    D_001721E0.f484 = 0;
    D_001721E0.f195 = 0;
    D_001721E0.f640 = 0;
}
