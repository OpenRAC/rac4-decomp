/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"
#include "names/level_11.h"
#include "names/levels.h"

extern Clip video_setup_clip;
extern u64 video_setup_image[];
#define DISPLAY_SETUP_CLIP D_L11_0023C900
#define DISPLAY_SETUP_IMAGE D_L11_002402C0

extern void dma_close_draw_section_forward(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void video_setup_screen_l11(s32 clear)
{
#include "display_setup.inc"
    dma_close_draw_section_forward();
}
