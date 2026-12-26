#include "common.h"
#include "names/game.h"

void ui_box_show(s32, s32);
void ui_box_hide(s32, s32);
void ui_box_set_corners(s32, s32, s32);

// For slots 0 to count - 1 run `ui_box_set_corners` (1) and `ui_box_show`; for the
// remaining slots up to 4 run `ui_box_hide`.
void ui_boxes_set_count(s32 param, s32 count) {
    s32 tmp_a;
    s32 tmp_b;
    s32 slot_a;
    s32 slot_b;

    slot_a = 0;
    if (count > 0) {
        tmp_a = 0;
        do {
            ui_box_set_corners(param, slot_a, 1);
            ui_box_show(param, slot_a);
            slot_a += 1;
            tmp_a = slot_a;
        } while (slot_a < count);
    }
    slot_b = count;
    if (slot_b < 4) {
        tmp_b = slot_b;
        do {
            ui_box_hide(param, tmp_b);
            slot_b += 1;
            tmp_b = slot_b;
        } while (slot_b < 4);
    }
}
