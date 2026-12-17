/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"

extern Clip D_L10_0023CB80;
extern u64 D_L10_00240540[];
#define DISPLAY_SETUP_CLIP D_L10_0023CB80
#define DISPLAY_SETUP_IMAGE D_L10_00240540

extern void func_L00_0071C800(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void func_L10_005060E0(s32 clear)
{
#include "display_setup.inc"
    func_L00_0071C800();
}
