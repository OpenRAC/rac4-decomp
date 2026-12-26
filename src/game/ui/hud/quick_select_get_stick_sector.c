#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern f32 hero_get_stick_angle(void *arg0);
extern u8 quick_select_angle_to_slot(f32 arg0);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern s32 weapon_is_owned();
extern s32 quick_select_sector_slots[];
extern s32 quick_select_page_items[];
extern s32 quick_select[];

/* Return the current character's table slot, or 4 when the angle is 360 or the slot is unavailable. */
s32 quick_select_get_stick_sector(void) {
    s32 index = gui_context_current();
    s32 *entry = (s32 *)((u8 *)quick_select + index * 0xB8);
    void *obj = local_hero_get(index);
    f32 angle = hero_get_stick_angle(obj);
    s32 slot;
    s32 value;
    s32 *row;

    if (angle != 360.0f) {
        slot = quick_select_angle_to_slot(angle);
        row = (s32 *)((u8 *)quick_select_page_items + (entry[0x23] << 5));
        value = row[quick_select_sector_slots[slot]];
        if (value == 0 || (weapon_is_owned(*(s32 *)((u8 *)obj + 0x26E4), value) & 0xFF) == 0) {
            slot = 4;
        }
    } else {
        slot = 4;
    }
    return slot;
}
