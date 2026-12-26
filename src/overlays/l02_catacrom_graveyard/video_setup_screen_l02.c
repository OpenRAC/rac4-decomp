/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"
#include "names/level_02.h"
#include "names/levels.h"

extern Clip D_L02_0023C9C0;
extern u64 vram_clear_image_buffer[];
#define DISPLAY_SETUP_CLIP D_L02_0023C9C0
#define DISPLAY_SETUP_IMAGE D_L02_00240380

extern void level_flush_guber_events(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void video_setup_screen_l02(s32 clear)
{
#include "display_setup.inc"
    level_flush_guber_events();
}
