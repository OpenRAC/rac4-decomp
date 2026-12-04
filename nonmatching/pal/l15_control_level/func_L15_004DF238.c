/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * SIZE 192/196. The compiler reuses the recently stored pointer instead of reloading it from state and moves the fallback store.
 * Reproduce: python3 tools/check_func.py --version pal func_L15_004DF238 nonmatching/pal/l15_control_level/func_L15_004DF238.c --diff
 */
#include "common.h"

extern s32 D_0021E754[];
extern s32 D_0021E758[];
extern u8 *D_0021E738[];
extern u8 *func_00511CC0(s32);

/* Choose two player records from the 0/1 pair, or the fallback record, and copy their +0x2EF0 words. */
void func_L15_004DF238(u8 *obj) {
    u8 *state;
    s32 which;

    state = *(u8 **)(obj + 0xAC);
    if (D_0021E754[0] == 0 && D_0021E758[0] == 1) {
        if (*(u8 **)(state + 0x280) == func_00511CC0(0)) {
            *(u8 **)(state + 0x280) = func_00511CC0(1);
            which = 0;
        } else {
            *(u8 **)(state + 0x280) = func_00511CC0(0);
            which = 1;
        }
        *(u8 **)(state + 0x284) = func_00511CC0(which);
        *(s32 *)(state + 0x1C4) = *(s32 *)(*(u8 **)(state + 0x280) + 0x2EF0);
        *(s32 *)(state + 0x1C8) = *(s32 *)(*(u8 **)(state + 0x284) + 0x2EF0);
    } else {
        *(u8 **)(state + 0x280) = func_00511CC0(0);
        *(u8 **)(state + 0x284) = 0;
        *(s32 *)(state + 0x1C8) = 0;
        *(s32 *)(state + 0x1C4) = *(s32 *)(D_0021E738[0] + 0x2EF0);
    }
}
