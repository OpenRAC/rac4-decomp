/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"
#include "names/level_15.h"
#include "names/levels.h"

extern Clip video_setup_clip;
extern u64 video_clear_image_buffer_l15[];
#define DISPLAY_SETUP_CLIP D_L15_0023C940
#define DISPLAY_SETUP_IMAGE D_L15_00240340

extern void func_L00_00722328(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void video_setup_screen_l15(s32 clear)
{
#include "display_setup.inc"
    func_L00_00722328();
}
