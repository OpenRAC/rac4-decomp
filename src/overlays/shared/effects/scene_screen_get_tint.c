#include "common.h"
#include "names/levels.h"

extern u32 func_L00_005BD140(u32 a, u32 b, f32 t);

/* Returns the screen's tint: 0x80808080 when its flicker is off, otherwise a color blended by
   the fade value at +0x38 between a few dark and light grays. */
u32 scene_screen_get_tint(u8 *screen)
{
    f32 fade;

    if (screen[0x31] != 0) {
        fade = *(f32 *)(screen + 0x38);
        if (fade != 0.0f) {
            if (fade > 0.25f) {
                return func_L00_005BD140(0xC0282828, 0xC0383838, (fade - 0.25f) / 0.75f);
            }
            if (fade > 0.0f) {
                return func_L00_005BD140(0xFF383838, 0xC0282828, fade * 4.0f);
            }
            if (fade < -0.5f) {
                return func_L00_005BD140(0xFF808080, 0x40383838, (fade - -0.5f) * -2.0f);
            }
            return func_L00_005BD140(0xC0383838, 0xFF808080, fade * -2.0f);
        }
        return 0xC0383838;
    }
    return 0x80808080;
}
