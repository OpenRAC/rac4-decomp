#include "common.h"
#include "pal/display_setup.h"
#include "names/pal/levels.h"

/* Configure the level display and drawing packets, optionally clearing video memory. */
void display_buffers_setup_l01(s32 clear)
{
#include "pal/display_setup.inc"
    func_L00_00726378();
}
