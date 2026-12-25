#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
float D_00220FEC = 0.18f, D_00220FF0 = 0.82f, D_00220FF4 = 0.18f, D_00220FF8 = 0.89f;
extern int screen_info[];
extern void draw_screen_rect(int, int, int, int, u64);
/* Draws a translucent dark rectangle over the middle of the screen, placed as fractions of the
   screen size. */
void loading_screen_panel_draw(void)
{
    float screen_width = (float)screen_info[0];
    float screen_height = (float)screen_info[1];
    draw_screen_rect((int)(screen_height * D_00220FF4), (int)(screen_height * D_00220FF8), (int)(screen_width * D_00220FEC), (int)(screen_width * D_00220FF0), 0x64191919);
}
