#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern f32 seconds_per_frame;

extern f32 angle_add_pal(f32, f32);
extern f32 math_sin(f32);
extern s32 color_mix_pal(u32, u32, f32);

/* While the hero's moby at +0x22F0 is shown and the conditions on +0x25CC, +0x2310 and +0x2318
   hold, advances the phase at +0x231C and blends the color at +0x60 of that moby between two
   values by its wave. */
void hero_pulse_part_color(u8 *hero) {
    u8 *obj = *(u8 **)(hero + 0x22F0);

    if (obj != NULL && *(s32 *)(hero + 0x25CC) != 0x63 && ((obj[0x34] ^ 1) & 1) &&
        *(s32 *)(hero + 0x2310) >= 0x13 && *(s32 *)(hero + 0x2318) == 3) {
        *(f32 *)(hero + 0x231C) = angle_add_pal(*(f32 *)(hero + 0x231C),
                                                seconds_per_frame * 3.4906585f * *(f32 *)(hero + 0x25C4));
        *(s32 *)(obj + 0x60) = color_mix_pal(0xFFDFDFDF, 0xFF20205F,
                                             math_sin(*(f32 *)(hero + 0x231C)) * 0.5f + 0.5f);
    }
}
