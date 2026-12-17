/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"

extern Clip D_L11_0023C900;
extern u64 D_L11_002402C0[];
#define DISPLAY_SETUP_CLIP D_L11_0023C900
#define DISPLAY_SETUP_IMAGE D_L11_002402C0

extern void func_L00_00703748(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void func_L11_004F2CE0(s32 clear)
{
#include "display_setup.inc"
    func_L00_00703748();
}
