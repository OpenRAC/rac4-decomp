/* cflags: -G0 */
/* PAL SCES_532.85 near miss. BYTES 8/172 (6 words differ).
 * First differing words at +0x78, +0x7C, +0x80, +0x84.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_0015B4A8 nonmatching/pal/core/func_0015B4A8.c --diff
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
extern s32 func_0015F4B0(void);
extern s32 func_01EC9730(s32, s32);

void func_0015B4A8(void)
{
    s32 value;
    void (*hook)(void);
    value = D_001721E0.f10;
    D_00212174 = value;
    if (D_001721E0.f258 == 1) {
        D_001721E0.f250 = 1;
        D_001721E0.f254 = value;
        func_0015F4B0();
    } else {
        D_001721E0.f250 = 0;
        func_01EC9730((s32)&D_001721E0.f254, D_001721E0.f8);
        if (D_001721E0.f10 == D_001721E0.f254) {
            D_001721E0.f250 = 1;
            func_0015F4B0();
        }
    }
    value = D_001721E0.f218;
    hook = D_0021DC14;
    D_001721E0.f220 = value;
    if (hook) hook();
}
