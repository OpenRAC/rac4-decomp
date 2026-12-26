#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x1C0];
    s32 unk1C0;
    s32 unk1C4;
} Type1;

extern s32 *hero_count_ptr;
s32 hero_pad_repeat_button_mask = 0;
s32 hero_pad_repeat_timers[2] = { 0 };
s32 hero_pad_repeat_held_buttons[2] = { 0 };
extern void *local_hero_get(s32 arg0);

// Per player, while the +0x2F00 object's +0x1C0 word stays the same non-zero value, stores it & `hero_pad_repeat_button_mask` at +0x1C4 after 20 calls then every 5; a change resets the count to 20.
void hero_pads_update_button_repeat(void)
{
    s32 i;

    for (i = 0; i < *hero_count_ptr; i++) {
        Type1 *obj = *(Type1 **)((u8 *)local_hero_get(i) + 0x2F00);

        if (obj == 0)
            continue;
        if (hero_pad_repeat_held_buttons[i] == obj->unk1C0 && hero_pad_repeat_held_buttons[i] != 0) {
            if (--hero_pad_repeat_timers[i] <= 0) {
                hero_pad_repeat_timers[i] = 5;
                obj->unk1C4 = obj->unk1C0 & hero_pad_repeat_button_mask;
            }
        } else {
            hero_pad_repeat_timers[i] = 20;
        }
        hero_pad_repeat_held_buttons[i] = obj->unk1C0;
    }
}
