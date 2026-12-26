#include "common.h"
#include "names/pal/levels.h"

/* Returns the image that shows why a room cannot be entered; 0 when it can. */
s32 arena_menu_get_entry_icon_level(u8 *bytes, s32 word) {
    if (bytes[0] != 0) return 0x754B;
    if (word != 0) return 0x756E;
    if (bytes[2] != 0) return 0x7546;
    if (bytes[1] != 0) return 0x754A;
    return 0;
}
