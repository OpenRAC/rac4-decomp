#include "common.h"
#include "names/level_00.h"

extern u8 mp_menu_vtable[];
s32 func_L00_00710750();
s32 func_L00_00712630();

/* Constructs a base widget, switches it to the menu vtable and initializes it; returns the menu. */
s64 func_L00_007125B8(char *menu, s32 desc) {
    func_L00_00710750(menu);
    *(s32 *)(menu + 88) = (s32)mp_menu_vtable;
    func_L00_00712630(menu, desc);
    return (s32)menu;
}
