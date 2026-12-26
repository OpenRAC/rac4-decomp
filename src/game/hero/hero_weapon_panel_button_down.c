#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 pad_button_remap_for_player();
extern u8 prompt_slots[];

/* Returns whether one of the buttons returned by `pad_button_remap_for_player` for action 0x10 is set in the
   hero's pad, using the word at 0x1A4 when pressed is set and at 0x1A0 otherwise. */
s32 hero_weapon_panel_button_down(u8 *hero, s32 pressed) {
    s32 mask;
    s32 t;

    if (*(s32 *)(hero + 0x2EE0) != 0)
        return 0;
    mask = pad_button_remap_for_player(0x10, *(s32 *)(hero + 0x2F10));
    if (mask & 0x10) {
        t = *(s32 *)(prompt_slots + *(s32 *)(hero + 0x2F10) * 0x1C);
        if (t != 0 && t != 0x12)
            mask &= ~0x10;
    }
    t = *(s32 *)(hero + 0x2F00);
    return ((pressed != 0 ? ((s32 *)t)[0x1A4 / 4] : ((s32 *)t)[0x1A0 / 4]) & mask) != 0;
}
