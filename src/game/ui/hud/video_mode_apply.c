#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void packet_wait_flags(s32);
extern void video_reset_mode(void);
extern void gfx_init_display(s32, s32, s32, s32, s32, s32);
extern void screen_effects_setup(void);
extern s32 progressive_scan;

/* Initialize the display, choose its mode bounds and refresh the output. */
void video_mode_apply(void)
{
    packet_wait_flags(1);
    video_reset_mode();
    if (progressive_scan)
        gfx_init_display(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
    else
        gfx_init_display(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
    screen_effects_setup();
}
