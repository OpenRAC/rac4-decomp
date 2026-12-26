#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
float loading_panel_left_fraction = 0.18f, loading_panel_right_fraction = 0.82f, loading_panel_top_fraction = 0.18f, loading_panel_bottom_fraction = 0.89f;
extern int screen_info[];
extern void draw_screen_rect(int, int, int, int, u64);
/* Draws a translucent dark rectangle over the middle of the screen, placed as fractions of the
   screen size. */
void loading_screen_panel_draw(void)
{
    float screen_width = (float)screen_info[0];
    float screen_height = (float)screen_info[1];
    draw_screen_rect((int)(screen_height * loading_panel_top_fraction), (int)(screen_height * loading_panel_bottom_fraction), (int)(screen_width * loading_panel_left_fraction), (int)(screen_width * loading_panel_right_fraction), 0x64191919);
}
