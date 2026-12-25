/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"

extern s32 draw_camera[];
extern s32 func_00452958(void *, void *, s32);

/* Draws the ribbon of a ribbon moby while the moby is alive. */
void func_L01_004337D0(u8 *moby) {
    u8 *vars;
    if (moby != 0) {
        u8 state = moby[0x20];
        if (state != 0xFE) {
            if (state != 0xFD) {
                vars = *(u8 **)(moby + 0xAC);
                if (vars != 0) {
                    func_00452958(draw_camera, vars + 0x40, *(s32 *)(vars + 0x10));
                }
            }
        }
    }
}
