#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_menu_vtable[];
s32 mp_widget_construct_base();
s32 mp_menu_init();

/* Constructs a base widget, switches it to the menu vtable and initializes it; returns the menu. */
s64 mp_menu_construct(char *menu, s32 desc) {
    mp_widget_construct_base(menu);
    *(s32 *)(menu + 88) = (s32)mp_menu_vtable;
    mp_menu_init(menu, desc);
    return (s32)menu;
}
