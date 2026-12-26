/* cflags: -O2 -G8 */
#include "common.h"

#include "pal/display_setup.h"
#include "names/pal/game.h"

extern void screen_effects_setup(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void video_setup_screen(s32 clear)
{
#include "pal/display_setup.inc"
    screen_effects_setup();
}
