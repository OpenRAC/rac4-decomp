/* C adapted from OpenRAC/rac4-decomp pull request #43 (SCES_532.85 reconstruction of the same routine) */
#include "common.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct { int f0, f4; } Type1;
typedef struct { int pad[9]; int f24, f28, f2C, f30, f34, f38; } Type2;
extern Type1 screen_info[];
extern Type2 hud_moby_state[];
/* Sets the screen rectangle the HUD mobys are drawn in and the offset of its center from the
   screen's center, in 1/16 pixels. */
void func_0046D6A8(int left, int right, int top, int bottom) {
    hud_moby_state[0].f24 = (int)(((unsigned int)((int)((unsigned int)left + (unsigned int)right) >> 1) - (unsigned int)(screen_info[0].f0 >> 1)) << 4);
    hud_moby_state[0].f28 = (int)(((unsigned int)((int)((unsigned int)top + (unsigned int)bottom) >> 1) - (unsigned int)(screen_info[0].f4 >> 1)) << 4);
    hud_moby_state[0].f2C = left;
    hud_moby_state[0].f30 = right;
    hud_moby_state[0].f34 = top;
    hud_moby_state[0].f38 = bottom;
}
