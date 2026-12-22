/* Not matching yet: EXACT bytes, but only with the scratchpad address written as a number (0x70002000), which
 * matched C may not use (docs/agents/levers.md, "Hardware registers"). Retail builds it with lui/ori; a symbol,
 * D_70002000, compiles to 32 words where retail has 34 (tools/try_func.py func_0046C690 --diff).
 * Not part of the build. C by SternalJet (#313). */
#include "common.h"

extern void func_004DD548(void *, s32, s32);
extern s32 D_00265BE0[];
extern s32 D_00221444;

void *func_0046C690(u8 *a0) {
    void *spad = (void *)0x70002000u;

    if (a0 == 0) {
        goto ret0;
    }
    if (*(u8 **)(a0 + 0x24) == 0) {
        return 0;
    }
    if ((*(u8 **)(a0 + 0x24))[0xF] == 0) {
    ret0:
        return 0;
    }
    D_00265BE0[0] = (s32)a0;
    D_00221444 = 1;
    D_00265BE0[1] = 0x1000;
    func_004DD548((void *)0x70002000u, 0x2000, 1);
    return *(s32 *)0x70002000u != 0 ? spad : 0;
}
