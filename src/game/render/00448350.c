/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"
#include "names/game_data.h"

extern Clip view_render_params;
extern u64 D_0023AC00[];
#define DISPLAY_SETUP_CLIP D_00237240
#define DISPLAY_SETUP_IMAGE D_0023AC00

extern void func_004F8758(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void func_00448350(s32 clear)
{
#include "display_setup.inc"
    func_004F8758();
}
