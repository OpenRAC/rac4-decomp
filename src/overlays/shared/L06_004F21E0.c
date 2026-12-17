/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"

extern Clip D_L06_0023C840;
extern u64 D_L06_00240240[];
#define DISPLAY_SETUP_CLIP D_L06_0023C840
#define DISPLAY_SETUP_IMAGE D_L06_00240240

extern void func_L00_00705648(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void func_L06_004F21E0(s32 clear)
{
#include "display_setup.inc"
    func_L00_00705648();
}
