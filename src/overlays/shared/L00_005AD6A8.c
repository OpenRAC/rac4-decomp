#include "common.h"

extern u32 func_L00_005BD140(u32 a, u32 b, f32 t);

u32 func_L00_005AD6A8(u8 *p)
{
    f32 t;

    if (p[0x31] != 0) {
        t = *(f32 *)(p + 0x38);
        if (t != 0.0f) {
            if (t > 0.25f) {
                return func_L00_005BD140(0xC0282828, 0xC0383838, (t - 0.25f) / 0.75f);
            }
            if (t > 0.0f) {
                return func_L00_005BD140(0xFF383838, 0xC0282828, t * 4.0f);
            }
            if (t < -0.5f) {
                return func_L00_005BD140(0xFF808080, 0x40383838, (t - -0.5f) * -2.0f);
            }
            return func_L00_005BD140(0xC0383838, 0xFF808080, t * -2.0f);
        }
        return 0xC0383838;
    }
    return 0x80808080;
}
