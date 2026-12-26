#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void fill_words(void *p, s32 v, s32 n);
extern s32 ui_palette_get_color(s32, s32);
extern s32 meter_overlay_state_short[];

// Initialize and populate struct
void meter_overlay_reset(void) {
    s32 *s0 = meter_overlay_state_short;

    fill_words(s0, 0, 0x38);

    *(s32 *)((u32)s0 + 0x10) = ui_palette_get_color(2, 0);
    *(s32 *)((u32)s0 + 0x14) = ui_palette_get_color(2, 1);

    *(u8 *)((u32)s0 + 0x24) = 1;
    *(s32 *)((u32)s0 + 0x18) = 0;
}
