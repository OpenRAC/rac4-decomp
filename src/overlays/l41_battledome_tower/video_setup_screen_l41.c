/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"
#include "names/level_41.h"
#include "names/levels.h"

extern Clip display_setup_clip_packet_l41;
extern u64 coll_line_hits_l41[];
#define DISPLAY_SETUP_CLIP D_L41_0023D400
#define DISPLAY_SETUP_IMAGE D_L41_00240DC0

extern void dma_close_draw_section_forward(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void video_setup_screen_l41(s32 clear)
{
#include "display_setup.inc"
    dma_close_draw_section_forward();
}
