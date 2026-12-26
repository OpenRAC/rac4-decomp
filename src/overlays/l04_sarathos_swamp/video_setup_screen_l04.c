/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"
#include "names/level_04.h"
#include "names/levels.h"

extern Clip video_setup_clip;
extern u64 video_setup_image[];
#define DISPLAY_SETUP_CLIP D_L04_0023C940
#define DISPLAY_SETUP_IMAGE D_L04_00240300

extern void dma_close_draw_section_forward(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void video_setup_screen_l04(s32 clear)
{
#include "display_setup.inc"
    dma_close_draw_section_forward();
}
