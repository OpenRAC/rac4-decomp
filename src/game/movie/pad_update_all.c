#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void pad_update(s32);
extern void hero_pads_update_button_repeat(void);
extern u8 main_pad_short[];
// Calls `pad_update` on each 0x5C0-byte entry of `main_pad_short` over 0x2E00 bytes, then calls `hero_pads_update_button_repeat`.
void pad_update_all(void) {
    s32 var_s0 = (s32)main_pad_short;
    s32 end = var_s0 + 0x2E00;
    do {
        pad_update(var_s0);
        var_s0 += 0x5C0;
    } while (var_s0 < end);
    hero_pads_update_button_repeat();
}
