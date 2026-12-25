/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void particle_free(u8 *);

/* Moves a particle, slows it, grows it and darkens its gray color by 4 each frame; frees it when
   the color reaches 0. */
void particle_update_darkening_puff(u8 *particle) {
    vu0_q damping;
    f32 size;
    vu0_q velocity;
    vu0_q new_velocity;
    f32 new_size;
    vu0_q position;
    u8 brightness;
    vu0_q new_position;
    s32 new_brightness;
    s32 value9;
    s32 value10;
    s32 value11;
    s32 value12;
    s32 value13;

    damping = vu0_scalar(0x3F79999A);
    size = *(f32 *)(particle + 0xC);
    velocity = *(vu0_q *)(particle + 0x20);
    new_velocity = vu0_scale_xyz(velocity, damping);
    new_size = (size + 6300.0f);
    position = *(vu0_q *)(particle + 0x10);
    brightness = *(u8 *)(particle + 0x4);
    new_position = vu0_add_xyz(position, new_velocity);
    *(vu0_q *)(particle + 0x10) = new_position;
    new_brightness = (brightness + -4);
    *(f32 *)(particle + 0xC) = new_size;
    *(vu0_q *)(particle + 0x20) = new_velocity;
    if (new_brightness <= 0) {
        particle_free(particle);
    } else {
        value9 = (new_brightness << 8);
        value10 = (value9 | 0x60000000);
        value11 = (new_brightness << 16);
        value12 = (value11 | value10);
        value13 = (value12 | new_brightness);
        *(s32 *)(particle + 0x4) = value13;
    }
}
