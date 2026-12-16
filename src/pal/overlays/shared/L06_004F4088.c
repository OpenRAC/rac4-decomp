#include "common.h"
#include "pal/display_setup.h"

/* Configure the level display and drawing packets, optionally clearing video memory. */
void func_L06_004F4088(s32 clear)
{
#include "pal/display_setup.inc"
    func_L00_00726378();
}
