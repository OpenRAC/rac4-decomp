#include "common.h"
#include "names/levels.h"
typedef struct { unsigned char pad0[0x5C]; s32 row_count; unsigned char pad60[0xC0]; s32 item_count; unsigned char pad124[0x400]; s32 selected_index; s32 f528; s32 first_visible; } TypeClamp;
// Constrain the selected item and the visible window to the available range.
void mp_menu_clamp_selection(TypeClamp *obj) {
    s32 x;
    if (obj->item_count - 1 < obj->selected_index) obj->selected_index = obj->item_count - 1;
    if (obj->item_count - obj->row_count < obj->first_visible) obj->first_visible = obj->item_count - obj->row_count;
    if (obj->first_visible > obj->selected_index) obj->first_visible = obj->selected_index;
    x = obj->selected_index + 1;
    x -= obj->row_count;
    if (obj->first_visible < x) obj->first_visible = x;
    if (obj->first_visible < 0) obj->first_visible = 0;
}
