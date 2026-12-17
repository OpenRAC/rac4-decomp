/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"

extern Clip D_L00_0023C640;
extern u64 D_L00_00240000[];
#define DISPLAY_SETUP_CLIP D_L00_0023C640
#define DISPLAY_SETUP_IMAGE D_L00_00240000

extern void func_L00_0068FA58(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void func_L00_005ACF68(s32 clear)
{
#include "display_setup.inc"
    func_L00_0068FA58();
}
