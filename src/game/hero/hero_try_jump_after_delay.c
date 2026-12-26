#include "common.h"
#include "names/game.h"

extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 pad_button_remap_for_player(s32, s32);
extern s32 hero_get_step_offset_from_direction(void *p);
extern s32 hero_get_stick_direction(void *p);

/* Check and trigger an action on the object when its state allows it. */
s32 hero_try_jump_after_delay(u8 *p)
{
    if (*(s16 *)(p + 0x3BA) != 0) {
        return 1;
    }
    if (*(s32 *)(p + 0x25CC) == 0xE) {
        return 0;
    }
    hero_get_stick_direction(p);
    hero_get_step_offset_from_direction(p);
    pad_button_remap_for_player(8, *(s32 *)(p + 0x2F10));
    if (*(s32 *)(p + 0x370) >= 7 && pad_pressed_within(pad_button_remap_for_player(0x40, *(s32 *)(p + 0x2F10)), 9, 0, *(s32 *)(p + 0x2F00)) != 0) {
        ((s32 (*)(void *, s32, s32, s32, s32))(*(void ***)(p + 0x14))[0x3C / 4])(p, 7, 1, 0, 1);
        return 1;
    }
    return 0;
}
