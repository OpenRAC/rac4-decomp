#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"
extern void gs_reset_path(void), gs_reset_graph(s32, s32, s32, s32);
extern s32 game_settings[];
extern s32 progressive_scan;
/* Resets the graphics path and video mode: 480p when progressive scan is on and the video
   standard is 0, otherwise interlaced NTSC or PAL (standard 1). A nonzero standard turns
   progressive scan off. */
void video_reset_mode(void)
{
    s32 video_standard;
    gs_reset_path();
    video_standard = game_settings[0];
    if (video_standard)
        progressive_scan = 0;
    if (progressive_scan)
        gs_reset_graph(0, 0, 80, 1);
    else
        gs_reset_graph(0, 1, video_standard == 1 ? 3 : 2, 0);
}
