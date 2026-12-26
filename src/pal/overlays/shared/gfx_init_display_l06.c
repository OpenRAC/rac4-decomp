#include "common.h"
#include "pal/display_setup.h"
#include "names/pal/levels.h"

/* Configure the level display and drawing packets, optionally clearing video memory. */
void gfx_init_display_l06(s32 clear)
{
#include "pal/display_setup.inc"
    gui_container_create_forward();
}
