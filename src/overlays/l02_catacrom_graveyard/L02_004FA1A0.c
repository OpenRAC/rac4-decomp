/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"

extern Clip D_L02_0023C9C0;
extern u64 D_L02_00240380[];
#define DISPLAY_SETUP_CLIP D_L02_0023C9C0
#define DISPLAY_SETUP_IMAGE D_L02_00240380

extern void func_L00_007122A8(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void func_L02_004FA1A0(s32 clear)
{
#include "display_setup.inc"
    func_L00_007122A8();
}
