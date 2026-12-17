/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"

extern Clip D_L05_0023CD80;
extern u64 D_L05_00240740[];
#define DISPLAY_SETUP_CLIP D_L05_0023CD80
#define DISPLAY_SETUP_IMAGE D_L05_00240740

extern void func_L00_0071D100(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void func_L05_0051E428(s32 clear)
{
#include "display_setup.inc"
    func_L00_0071D100();
}
