/* cflags: -O2 -G8 */
#include "common.h"

#include "pal/display_setup.h"

extern void func_004F8758(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void func_00448990(s32 clear)
{
#include "pal/display_setup.inc"
    func_004F8758();
}
