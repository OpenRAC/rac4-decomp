/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"

extern Clip D_L14_0023CA40;
extern u64 D_L14_00240400[];
#define DISPLAY_SETUP_CLIP D_L14_0023CA40
#define DISPLAY_SETUP_IMAGE D_L14_00240400

extern void func_L00_0071C800(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void func_L14_005050A8(s32 clear)
{
#include "display_setup.inc"
    func_L00_0071C800();
}
