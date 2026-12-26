#include "common.h"
#include "names/pal/game.h"

typedef s32 (*Handler)(void *, s32, s32, s32, s32);

extern void hero_get_stick_direction(void *);
extern void hero_get_step_offset_from_direction(void *);
extern s32 pad_button_remap_for_player(s32, s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);

// Returns 1 at once when the halfword at +0x3BA is set. Otherwise, unless the word at +0x25CC is
// 14, runs `hero_get_stick_direction` and `hero_get_step_offset_from_direction`, calls `pad_button_remap_for_player` with 8 and, when the word at +0x370
// is at least 6 and `pad_pressed_within` accepts `pad_button_remap_for_player`(0x40, ...), calls the handler at +0x3C of
// the table at +0x14 with (arg0, 7, 1, 0, 1) and returns 1. Returns 0 otherwise.
s32 hero_try_jump_after_delay(u8 *arg0) {
    if (*(s16 *)(arg0 + 0x3BA) != 0) {
        return 1;
    }
    if (*(s32 *)(arg0 + 0x25CC) == 0xE) {
        return 0;
    }
    hero_get_stick_direction(arg0);
    hero_get_step_offset_from_direction(arg0);
    pad_button_remap_for_player(8, *(s32 *)(arg0 + 0x2F10));
    if (*(s32 *)(arg0 + 0x370) < 6) {
        return 0;
    }
    if (pad_pressed_within(pad_button_remap_for_player(0x40, *(s32 *)(arg0 + 0x2F10)), 7, 0, *(s32 *)(arg0 + 0x2F00)) == 0) {
        return 0;
    }
    (*(Handler *)(*(u8 **)(arg0 + 0x14) + 0x3C))(arg0, 7, 1, 0, 1);
    return 1;
}
