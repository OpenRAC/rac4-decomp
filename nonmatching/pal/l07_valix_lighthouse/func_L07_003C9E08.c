/* PAL SCES_532.85 near miss.
 * BYTES 141/312 (47 words). The float constant is hoisted, two pvar stores are exchanged, and the mode dispatch uses a different schedule.
 * Reproduce: python3 tools/check_func.py --version pal func_L07_003C9E08 nonmatching/pal/l07_valix_lighthouse/func_L07_003C9E08.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *D_00222694;
extern s32 D_0021EAD8;
extern void func_00474368(u8 *moby, s32 state, s32 anim);
extern void func_0046C6B0(u8 *moby);

/* State 0: copy the moby basis into pvars, then branch on D_0021EAD8. */
void func_L07_003C9E08(u8 *moby) {
    u8 *vars;
    s32 mode;
    s32 slot;
    s32 state;
    f32 scale;

    vars = *(u8 **)(moby + 0xAC);
    slot = *(s32 *)(vars + 0x08);
    *(s32 *)(vars + 0x14) = 0;
    *(f32 *)(vars + 0x1C) = *(f32 *)(D_00222694 + (slot << 8) + 0xF8);
    *(s32 *)(vars + 0x18) = 0;
    *(u128 *)(vars + 0x20) = *(u128 *)(moby + 0x10);
    *(f32 *)(vars + 0x30) = 3.31f;
    moby[0x30] = 0xFF;
    func_00474368(moby, 1, -1);
    mode = D_0021EAD8;
    if (mode == 2) {
        func_00474368(moby, 1, -1);
        return;
    }
    if (mode == 3) {
        slot = *(s32 *)vars;
        if (slot >= 0) {
            func_0046C6B0(D_00222694 + (slot << 8));
            *(s32 *)vars = -1;
        }
        scale = 4.0f;
        state = 5;
    } else if (mode >= 4) {
        slot = *(s32 *)vars;
        if (slot >= 0) {
            func_0046C6B0(D_00222694 + (slot << 8));
            *(s32 *)vars = -1;
        }
        scale = 5.0f;
        state = 10;
    } else {
        func_0046C6B0(moby);
        return;
    }
    *(f32 *)(vars + 0x14) = scale;
    func_00474368(moby, state, -1);
}
