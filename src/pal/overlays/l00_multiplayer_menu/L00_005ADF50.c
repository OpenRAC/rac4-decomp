#include "common.h"
#include "pal/display_setup.h"

extern void func_L00_0068FA58(void);

/* Configure the menu display and drawing packets, optionally clearing video memory. */
void func_L00_005ADF50(s32 clear)
{
#include "pal/display_setup.inc"
    func_L00_0068FA58();
}
