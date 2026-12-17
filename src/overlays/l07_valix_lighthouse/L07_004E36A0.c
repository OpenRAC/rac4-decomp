/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"

extern Clip D_L07_0023C800;
extern u64 D_L07_002401C0[];
#define DISPLAY_SETUP_CLIP D_L07_0023C800
#define DISPLAY_SETUP_IMAGE D_L07_002401C0

extern void func_L00_00702C48(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void func_L07_004E36A0(s32 clear)
{
#include "display_setup.inc"
    func_L00_00702C48();
}
