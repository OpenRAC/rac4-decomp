#include "common.h"
#include "names/levels.h"

extern s32 D_004B38E8[];

/* Return entry index of the table at D_004B38E8, or -1 for the entries 8 and 9 it leaves out. */
s32 item_select_get_split_screen_weapon_mp_menu(s32 index) {
    if (index == 8 || index == 9) {
        return -1;
    }
    return D_004B38E8[index];
}
