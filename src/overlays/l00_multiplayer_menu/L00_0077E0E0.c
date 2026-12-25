#include "common.h"
#include "names/level_00.h"

extern char *mp_menu_manager;
/* Returns the byte at +0x5E of the online menu state. */
s32 func_L00_0077E0E0(void)
{ return *(u8 *)(mp_menu_manager+94); }
