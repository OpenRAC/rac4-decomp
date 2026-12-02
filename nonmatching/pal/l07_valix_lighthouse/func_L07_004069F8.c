/* PAL SCES_532.85 near miss.
 * BYTES 33/128 (15 words). The pvar pointer and state constant trade argument registers, changing the delay slot and one address setup.
 * Reproduce: python3 tools/check_func.py --version pal func_L07_004069F8 nonmatching/pal/l07_valix_lighthouse/func_L07_004069F8.c --diff
 */
#include "common.h"

s32 D_00220EE4 = 0x0039D2A0;
s32 D_00220EE8 = 0x7F804020;
s32 D_00220EEC = 0x00804020;

extern f32 D_0039D300[];
extern f32 D_0039D318[];
extern f32 D_0039D330[];
extern void func_L01_00516098(u8 *moby);

/* Fill class 0x26B5 pvar slots once, then run the shared moby handler. */
void func_L07_004069F8(u8 *moby) {
    u8 *vars;

    if (moby[0x20] == 0) {
        vars = *(u8 **)(moby + 0xAC);
        moby[0x20] = 1;
        *(f32 **)(vars + 0x14) = D_0039D300;
        *(f32 **)(vars + 0x10) = D_0039D318;
        *(s32 *)(vars + 0x0C) = 0;
        *(s32 *)(vars + 0x04) = D_00220EE4;
        *(s32 *)(vars + 0x18) = D_00220EE8;
        *(f32 **)(vars + 0x08) = D_0039D330;
        *(s32 *)(vars + 0x1C) = D_00220EEC;
        *(s32 *)(vars + 0x00) = 0;
        *(s32 *)(vars + 0x20) = D_00220EE8;
    }
    func_L01_00516098(moby);
}
