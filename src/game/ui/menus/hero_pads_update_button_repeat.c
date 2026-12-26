#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void *local_hero_get(s32 arg0);

extern s32 *hero_count_ptr;
s32 hero_pad_repeat_button_mask = 0;
s32 hero_pad_repeat_timers[2] = { 0 };
s32 hero_pad_repeat_held_buttons[2] = { 0 };

/* Update controller button auto-repeat timers and emit repeated presses. */
void hero_pads_update_button_repeat(void)
{
    s32 i;
    u8 *obj;
    u8 *pad;

    for (i = 0; i < *hero_count_ptr; i++) {
        obj = (u8 *)local_hero_get(i);
        pad = *(u8 **)(obj + 0x2F00);
        if (pad != 0) {
            if (hero_pad_repeat_held_buttons[i] == *(s32 *)(pad + 0x1C0) && hero_pad_repeat_held_buttons[i] != 0) {
                hero_pad_repeat_timers[i]--;
                if (hero_pad_repeat_timers[i] <= 0) {
                    hero_pad_repeat_timers[i] = 5;
                    *(s32 *)(pad + 0x1C4) = *(s32 *)(pad + 0x1C0) & hero_pad_repeat_button_mask;
                }
            } else {
                hero_pad_repeat_timers[i] = 0x14;
            }
            hero_pad_repeat_held_buttons[i] = *(s32 *)(pad + 0x1C0);
        }
    }
}
