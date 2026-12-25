#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern f32 seconds_per_frame;
extern f32 func_L00_005BCE18(f32 x);
extern f32 func_L00_005BCFE8(f32 a, f32 b);
extern u32 func_L00_005BD140(u32 a, u32 b, f32 t);

/* While the hero's moby at +0x22F0 is shown and the conditions on +0x25CC, +0x2310 and +0x2318
   hold, advances the phase at +0x231C and blends the color at +0x60 of that moby between two
   values by its wave. */
void hero_pulse_part_color(u8 *hero) {
    u8 *part;
    f32 phase;

    part = *(u8 **)(hero + 0x22F0);
    if (part != 0 && *(s32 *)(hero + 0x25CC) != 0x63 && ((part[0x34] ^ 1) & 1) && *(s32 *)(hero + 0x2310) >= 0x17 && *(s32 *)(hero + 0x2318) == 3) {
        phase = func_L00_005BCFE8(*(f32 *)(hero + 0x231C), seconds_per_frame * 3.4906585f * *(f32 *)(hero + 0x25C4));
        *(f32 *)(hero + 0x231C) = phase;
        *(u32 *)(part + 0x60) = func_L00_005BD140(0xFFDFDFDF, 0xFF20205F, (func_L00_005BCE18(phase) * 0.5f) + 0.5f);
    }
}
