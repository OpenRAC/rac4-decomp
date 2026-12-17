/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"

extern Clip D_L15_0023C940;
extern u64 D_L15_00240340[];
#define DISPLAY_SETUP_CLIP D_L15_0023C940
#define DISPLAY_SETUP_IMAGE D_L15_00240340

extern void func_L00_00722328(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void func_L15_00517100(s32 clear)
{
#include "display_setup.inc"
    func_L00_00722328();
}
