/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern f32 hero_motion_rate_scale;
extern f32 seconds_per_frame;
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void hero_spring_yaw_to_stick(void *, f32, f32, f32, s32);
extern f32 angle_spring_step(void *, void *, f32, f32, f32, f32, s32);

/* Springs the hero's yaw toward the wanted heading with the given gain, damping and rate cap and
   stores the angle left. Strafing raises the gain and cap to a minimum; a tilted frame goes
   through `hero_spring_yaw_to_stick`. */
void hero_turn_to_heading(u8 *a0, s32 a1, f32 a2, f32 a3, f32 a4)
{
    if (*(s32 *)(a0 + 0x25CC) != 0x3F && *(s32 *)(a0 + 0x1AE0) != 0) {
        f32 clamp1;
        f32 clamp0;

        if (a0[0x265A] == 0) {
            if (pad_pressed_within(0x28, 2, 0, *(s32 *)(a0 + 0x2F00)) == 0) {
                goto clamped;
            }
        }
        if (*(s32 *)(a0 + 0x2318) != 1) {
            clamp1 = hero_motion_rate_scale * 0.2f;
            clamp0 = seconds_per_frame * 52.35987854003906f;
            clamp1 *= *(f32 *)(a0 + 0x25C4);
            clamp0 *= *(f32 *)(a0 + 0x25C4);
            a2 = a2 < clamp1 ? clamp1 : a2;
            a4 = a4 < clamp0 ? clamp0 : a4;
        }
    }

clamped:
    if (a0[0x2659] != 0) {
        hero_spring_yaw_to_stick(a0, a2, a3, a4, a1);
    } else {
        *(f32 *)(a0 + 0x17A8) = angle_spring_step(a0 + 0xB8, a0 + 0x17A4,
                                               *(f32 *)(a0 + 0x17A0), a2, a3, a4, a1);
    }
}
