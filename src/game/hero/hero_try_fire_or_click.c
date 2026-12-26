#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 pad_buttons_latest(s32);
extern void sound_play_moby(s32, s32, s32);
extern void sound_play_class_on_moby(s32, s32, s32, s32);
extern s32 weapon_has_ammo(s32, s32);
extern s32 is_online_game;

// For the object: when `weapon_has_ammo` accepts its +0x26E4 and +0x2318 words,
// call the method at +0x3C of its +0x14 table with (0x91, 1, 0, 1). Otherwise,
// unless the +0x2FC8 flag is already set, and when `pad_buttons_latest` of its +0x2F00
// value overlaps the +0x2300 mask, start a notice (`sound_play_class_on_moby` in mode 1 of
// `is_online_game`, else `sound_play_moby`) and set the flag.
void hero_try_fire_or_click(void *param) {
    u8 *object = param;
    s32 value;
    s32 (*callback)(void *, s32, s32, s32, s32);

    if (weapon_has_ammo(*(s32 *)(object + 0x26E4), *(s32 *)(object + 0x2318)) != 0) {
        callback = *(void **)(*(s32 *)(object + 0x14) + 0x3C);
        callback(param, 0x91, 1, 0, 1);
        return;
    }
    if (object[0x2FC8] != 0) {
        return;
    }
    value = pad_buttons_latest(*(s32 *)(object + 0x2F00)) & *(s32 *)(object + 0x2300);
    if (value == 0) {
        return;
    }
    if (is_online_game == 1) {
        sound_play_class_on_moby(0x39, 0, *(s32 *)(object + 0x2EF0), 0x251C);
    } else {
        sound_play_moby(0x28, 0, *(s32 *)(object + 0x2EF0));
    }
    object[0x2FC8] = 1;
}
