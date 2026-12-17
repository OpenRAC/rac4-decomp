/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"

extern Clip D_L41_0023D400;
extern u64 D_L41_00240DC0[];
#define DISPLAY_SETUP_CLIP D_L41_0023D400
#define DISPLAY_SETUP_IMAGE D_L41_00240DC0

extern void func_L00_00703748(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void func_L41_004C14C0(s32 clear)
{
#include "display_setup.inc"
    func_L00_00703748();
}
