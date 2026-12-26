#include "common.h"
#include "names/game.h"

extern void gui_layout_instantiate(s32 *group, s32 type, s32 owner);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_group_append_element(u32 id, s32 amount);

/* Inserts a row at the given index, or appends it when the index is negative, shifting later
   rows up and keeping the selection on the same row. */
void ui_list_insert_row(void *list, s32 value, s32 index) {
    s32 temp_a0_2;
    s32 temp_v1_2;
    s32 var_a2;
    s32 var_a3;
    s32 slot;
    u8 *temp_a0;
    u8 *temp_v0;
    u8 *temp_v1;

    slot = index;
    if (slot < 0) {
        slot = *(s32 *)((u8 *)list + 0x50);
    }
    temp_v0 = (u8 *)(*(s32 *)((u8 *)list + 0x50) * 0x18 + *(s32 *)((u8 *)list + 0x34));
    if (*(u8 *)(temp_v0 + 0xD) == 0) {
        *(u8 *)(temp_v0 + 0xD) = 1;
        gui_layout_instantiate((s32 *)(*(s32 *)((u8 *)list + 0x34) + *(s32 *)((u8 *)list + 0x50) * 0x18 + 4), *(s32 *)((u8 *)list + 0x3C), -1);
        gui_group_append_element(*(s32 *)((u8 *)list + 0x2C) + 2, *(s32 *)(*(s32 *)((u8 *)list + 0x50) * 0x18 + *(s32 *)((u8 *)list + 0x34) + 4));
    }
    gui_element_set_visible(*(s32 *)(*(s32 *)((u8 *)list + 0x50) * 0x18 + *(s32 *)((u8 *)list + 0x34) + 4), 1);
    var_a3 = *(s32 *)((u8 *)list + 0x50);
    if (slot < var_a3) {
        var_a2 = var_a3 * 0x18;
        do {
            var_a3 -= 1;
            temp_a0 = (u8 *)(var_a2 + *(s32 *)((u8 *)list + 0x34));
            *(u8 *)temp_a0 = *(u8 *)(temp_a0 - 0x18);
            temp_v1 = (u8 *)(var_a2 + *(s32 *)((u8 *)list + 0x34));
            *(s32 *)(temp_v1 + 8) = *(s32 *)(temp_v1 - 0x10);
            *(u8 *)(var_a2 + *(s32 *)((u8 *)list + 0x34) + 0xC) = 1;
            var_a2 -= 0x18;
        } while (slot < var_a3);
    }
    temp_v1_2 = slot * 0x18;
    *(u8 *)(temp_v1_2 + *(s32 *)((u8 *)list + 0x34)) = 1;
    *(s32 *)(temp_v1_2 + *(s32 *)((u8 *)list + 0x34) + 8) = value;
    *(u8 *)(temp_v1_2 + *(s32 *)((u8 *)list + 0x34) + 0xC) = 1;
    temp_a0_2 = *(s32 *)((u8 *)list + 0x54);
    if (temp_a0_2 < 0) {
        *(s32 *)((u8 *)list + 0x54) = 0;
    } else if (temp_a0_2 >= slot) {
        *(s32 *)((u8 *)list + 0x54) = temp_a0_2 + 1;
    }
    *(s32 *)((u8 *)list + 0x50) = *(s32 *)((u8 *)list + 0x50) + 1;
    *(s32 *)((u8 *)list + 0x58) = *(s32 *)((u8 *)list + 0x58) | 3;
}
