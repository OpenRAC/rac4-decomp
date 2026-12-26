#include "common.h"
#include "names/game.h"

extern void beam_tip_flash(void *, s32, s32, s32);

/* Runs `beam_tip_flash` for the two side beams of the moby, unless it is NULL or being removed. */
void mine_launcher_flash_beams(u8 *moby) {
    s32 vars;
    u8 state;

    if (moby != NULL) {
        state = moby[0x20];
        if (state != 0xFE) {
            if (state != 0xFD) {
                vars = *(s32 *)(moby + 0xAC);
                beam_tip_flash(moby, vars + 0x290, vars + 0x1C, vars + 0x1E);
                beam_tip_flash(moby, vars + 0x310, vars + 0x1D, vars + 0x1F);
            }
        }
    }
}
