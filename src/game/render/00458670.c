#include "common.h"
#include "names/resident_data.h"
extern void func_00131968(void), func_00138350(s32, s32, s32, s32);
extern s32 D_00171D38[];
extern s32 progressive_scan;
/* Resets the graphics path and video mode: 480p when progressive scan is on and the video
   standard is 0, otherwise interlaced NTSC or PAL (standard 1). A nonzero standard turns
   progressive scan off. */
void func_00458670(void)
{
    s32 video_standard;
    func_00131968();
    video_standard = D_00171D38[0];
    if (video_standard)
        progressive_scan = 0;
    if (progressive_scan)
        func_00138350(0, 0, 80, 1);
    else
        func_00138350(0, 1, video_standard == 1 ? 3 : 2, 0);
}
