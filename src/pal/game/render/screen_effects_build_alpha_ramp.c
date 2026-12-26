/* cflags: @divpad */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 screen_effects_alpha_clut[];

extern f32 lerp_float(f32 a, f32 b, f32 t);
extern void flush_cache(s32);

/* Builds a 256-entry eased ramp, then writes its inverted halves into the alpha byte of a swizzled CLUT. */
void screen_effects_build_alpha_ramp(void)
{
    u8 ramp[256];
    s32 i;

    for (i = 0; i < 256; i++) {
        f32 t = 1.0f - i / 255.0f;

        ramp[i] = lerp_float(i, (1.0f - t * t) * 255.0f, 0.8f);
    }
    for (i = 0; i < 256; i++) {
        screen_effects_alpha_clut[(i & 0xE7) | ((i & 8) << 1) | ((i & 0x10) >> 1)] = ((0xFF - ramp[i]) >> 1) << 24;
    }
    flush_cache(0);
}
