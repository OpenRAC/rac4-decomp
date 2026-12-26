/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"
#include "names/level_07.h"
#include "names/levels.h"

extern Clip display_setup_clip_view;
extern u64 display_setup_image[];
#define DISPLAY_SETUP_CLIP D_L07_0023C800
#define DISPLAY_SETUP_IMAGE D_L07_002401C0

extern void func_L00_00702C48(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void video_setup_screen_l07(s32 clear)
{
#include "display_setup.inc"
    func_L00_00702C48();
}
