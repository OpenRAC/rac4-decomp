#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 state;
} MpWidget;

typedef struct {
    u8 pad0[0x5C];
    s32 row_count;
    u8 pad1[0x120 - 0x60];
    s32 item_count;
    MpWidget *items[0x100];
    s32 selected_index;
    s32 previous_index;
    s32 first_visible;
} MpMenu;

// Set the selected index +0x524 from value (-1 and -2 search for an entry whose type is not 3), then copy it to +0x528.
void mp_menu_set_selected_index(MpMenu *obj, s32 value) {
    s32 i;

    if (value == -1) {
        obj->selected_index = value;
        obj->first_visible = 0;
        for (i = 0; i < obj->item_count; i++) {
            if (obj->items[i]->state != 3) {
                break;
            }
        }
        if (i < obj->item_count) {
            obj->selected_index = i;
        }
    } else if (value == -2) {
        obj->selected_index = -1;
        obj->first_visible = obj->item_count - obj->row_count;
        for (value = obj->item_count - 1; value >= 0; value--) {
            if (obj->items[value]->state != 3) {
                break;
            }
        }
        if (value >= 0) {
            obj->selected_index = value;
        }
    } else if (value >= 0 && value < obj->item_count) {
        obj->selected_index = value;
    }
    obj->previous_index = obj->selected_index;
}
