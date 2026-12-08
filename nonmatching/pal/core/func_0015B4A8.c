/* cflags: -G0 */
/* Not matched: PAL SCES_532.85.
 * BYTES 11/172 (9 words differ).
 * The 9 differing words all belong to the tail (f220 = f218, then the D_0021DC14 hook). Retail
 * rematerialises the D_001721E0 base for it in $v1 (+0x48, +0x68, +0x74, ours $v0) and loads the
 * hook into $a0 before the f218 load; ours loads f218 first and the hook into $v1.
 * Reproduce: python3 tools/check_func.py --version pal func_0015B4A8 nonmatching/pal/core/func_0015B4A8.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[4];
    s32 f10;
    u8 pad14[0x218 - 0x14];
    s32 f218;
    u8 pad21C[4];
    s32 f220;
    u8 pad224[0x250 - 0x224];
    u8 f250;
    u8 pad251[3];
    s32 f254;
    s32 f258;
} Type1;

extern Type1 D_001721E0;
extern s32 D_00212174;
extern void (*D_0021DC14)(void);
extern void func_0015F4B0(void);
extern s32 func_01EC9730(s32, s32);

/* Copies f10, syncs f254/f250 (via func_01EC9730 when f258 != 1), then calls the optional hook. */
void func_0015B4A8(void)
{
    D_00212174 = D_001721E0.f10;
    if (D_001721E0.f258 == 1) {
        D_001721E0.f250 = 1;
        D_001721E0.f254 = D_001721E0.f10;
        func_0015F4B0();
    } else {
        D_001721E0.f250 = 0;
        func_01EC9730((s32)&D_001721E0.f254, D_001721E0.f8);
        if (D_001721E0.f10 == D_001721E0.f254) {
            D_001721E0.f250 = 1;
            func_0015F4B0();
        }
    }
    D_001721E0.f220 = D_001721E0.f218;
    if (D_0021DC14 != 0) {
        D_0021DC14();
    }
}
