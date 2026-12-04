/* PAL SCES_532.85 near miss.
 * BYTES 16/192. The object move and the state constants 2 and 3 are exchanged around the shared call.
 * Reproduce: python3 tools/check_func.py --version pal func_L10_004DE7B0 nonmatching/pal/l10_torval_ruins/func_L10_004DE7B0.c --diff
 */
#include "common.h"

extern void func_L10_004DE870(u8 *);
extern void func_00453D20(s16 *);
extern s32 func_L01_00589E70(u8 *);
extern void func_00474368(u8 *, s32, s32);
extern const char *func_0045E850(s32);
extern void func_L01_005DBFA0(s32, s32, s32);

// Advance a Torval moby: set up state 0, step states 1 and 2, then show the timer string.
void func_L10_004DE7B0(u8 *moby) {
    u8 *vars;
    s32 state;
    s32 mode;

    vars = *(u8 **)(moby + 0xAC);
    if (moby[0x20] == 0) {
        func_L10_004DE870(moby);
    }
    state = moby[0x20];
    if (state != 2) {
        if (state < 3) {
            if (state == 1 && (moby[0xBE] & 4) != 0) {
                mode = 2;
                goto invoke;
            }
        }
    } else {
        func_00453D20((s16 *)(vars + 0x76));
        if (func_L01_00589E70(moby) != 0) {
            mode = 3;
            goto invoke;
        }
    }
    goto show;
invoke:
    func_00474368(moby, mode, -1);
show:
    if (moby[0x20] >= 2) {
        func_L01_005DBFA0(0, (s32)func_0045E850(0x255D), *(s16 *)(vars + 0x76));
    }
}
