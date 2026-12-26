/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"
#include "names/level_14.h"
#include "names/levels.h"

extern Clip video_setup_clip;
extern u64 video_setup_image[];
#define DISPLAY_SETUP_CLIP D_L14_0023CA40
#define DISPLAY_SETUP_IMAGE D_L14_00240400

extern void guber_type7_node_init(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void video_setup_screen_l14(s32 clear)
{
#include "display_setup.inc"
    guber_type7_node_init();
}
