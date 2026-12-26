/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"
#include "names/game.h"
#include "names/game_data.h"

extern Clip view_render_params;
extern u64 shared_scratch_buffer[];
#define DISPLAY_SETUP_CLIP D_00237240
#define DISPLAY_SETUP_IMAGE D_0023AC00

extern void screen_effects_setup(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void video_setup_screen(s32 clear)
{
#include "display_setup.inc"
    screen_effects_setup();
}
