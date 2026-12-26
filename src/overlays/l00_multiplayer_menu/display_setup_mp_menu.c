/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"
#include "names/level_00.h"
#include "names/levels.h"

extern Clip view_projection_state_l00;
extern u64 D_L00_00240000[];
#define DISPLAY_SETUP_CLIP D_L00_0023C640
#define DISPLAY_SETUP_IMAGE D_L00_00240000

extern void screen_effects_init_forward(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void display_setup_mp_menu(s32 clear)
{
#include "display_setup.inc"
    screen_effects_init_forward();
}
