#include "common.h"
#include "pal/display_setup.h"
#include "names/pal/levels.h"

/* Configure the level display and drawing packets, optionally clearing video memory. */
void video_setup_screen_l15(s32 clear)
{
#include "pal/display_setup.inc"
    func_L00_00709408();
}
