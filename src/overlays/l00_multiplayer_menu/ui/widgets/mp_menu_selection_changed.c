#include "common.h"
#include "names/levels.h"

/* Returns whether the selection differs from the previous one. */
s32 mp_menu_selection_changed(void *menu) {
    return *(u32*)((u8*)menu + 0x524) != *(u32*)((u8*)menu + 0x528);
}
