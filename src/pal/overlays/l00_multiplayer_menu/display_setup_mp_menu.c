#include "common.h"
#include "pal/display_setup.h"
#include "names/pal/levels.h"

extern void screen_effects_init_forward(void);

/* Configure the menu display and drawing packets, optionally clearing video memory. */
void display_setup_mp_menu(s32 clear)
{
#include "pal/display_setup.inc"
    screen_effects_init_forward();
}
