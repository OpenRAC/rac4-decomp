/* C adapted from OpenRAC/rac4-decomp pull request #43 (SCES_532.85 reconstruction of the same routine) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct { int width, height; } ScreenInfo;
typedef struct { int pad[9]; int center_offset_x, center_offset_y, left, right, top, bottom; } HudMobyState;
extern ScreenInfo screen_info[];
extern HudMobyState hud_moby_state[];
/* Sets the screen rectangle the HUD mobys are drawn in and the offset of its center from the
   screen's center, in 1/16 pixels. */
void hud_moby_set_window(int left, int right, int top, int bottom) {
    hud_moby_state[0].center_offset_x = (int)(((unsigned int)((int)((unsigned int)left + (unsigned int)right) >> 1) - (unsigned int)(screen_info[0].width >> 1)) << 4);
    hud_moby_state[0].center_offset_y = (int)(((unsigned int)((int)((unsigned int)top + (unsigned int)bottom) >> 1) - (unsigned int)(screen_info[0].height >> 1)) << 4);
    hud_moby_state[0].left = left;
    hud_moby_state[0].right = right;
    hud_moby_state[0].top = top;
    hud_moby_state[0].bottom = bottom;
}
