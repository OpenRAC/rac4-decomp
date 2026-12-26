/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"
#include "names/level_05.h"
#include "names/levels.h"

extern Clip display_setup_clip_packet_l05;
extern u64 D_L05_00240740[];
#define DISPLAY_SETUP_CLIP D_L05_0023CD80
#define DISPLAY_SETUP_IMAGE D_L05_00240740

extern void guber_type7_node_update(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void video_setup_screen_l05(s32 clear)
{
#include "display_setup.inc"
    guber_type7_node_update();
}
