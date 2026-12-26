/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"
#include "names/level_06.h"
#include "names/levels.h"

extern Clip display_setup_clip_packet_l06;
extern u64 display_setup_image_packet_l06[];
#define DISPLAY_SETUP_CLIP D_L06_0023C840
#define DISPLAY_SETUP_IMAGE D_L06_00240240

extern void gui_container_create_forward(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void gfx_init_display_l06(s32 clear)
{
#include "display_setup.inc"
    gui_container_create_forward();
}
