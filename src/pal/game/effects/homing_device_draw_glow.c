#include "common.h"
#include "names/pal/game.h"

void draw_billboard(const f32 *position,s32 texture,u32 color,s32 style,f32 size,f32 depth,f32 rotation);
f32 angle_add_pal(f32 angle,f32 change);
f32 rand_angle_pal(void);

/* Draw callback that renders a layered glow of seven sprites at the moby's position, turning the
   angle at pvars 0x10 by one degree per call. */
void homing_device_draw_glow(void *moby) {
    f32 *moby_floats;
    f32 angle;
    void *pvars;

    pvars = (*(void **)((s8 *)(moby) + (0xAC)));
    moby_floats = moby;
    angle = angle_add_pal((*(f32 *)((s8 *)(pvars) + (0x10))), 0.017453292f);
    (*(f32 *)((s8 *)(pvars) + (0x10))) = angle;
    draw_billboard(moby_floats + 4, 0x39, 0x40505050U, 1, 0.5f, 0.08f, angle_add_pal(angle * 2.5f, 0.0f));
    draw_billboard(moby_floats + 4, 0x2A, 0x207F2040U, 1, 0.5f, 0.08f, angle_add_pal(-(*(f32 *)((s8 *)(pvars) + (0x10))) * 1.5f, 0.0f));
    draw_billboard(moby_floats + 4, 0x2C, 0x207F2040U, 1, 0.5f, 0.08f, angle_add_pal((*(f32 *)((s8 *)(pvars) + (0x10))), 0.0f));
    draw_billboard(moby_floats + 4, 0x31, 0x20FF7F00U, 1, 0.36f, 0.08f, (*(f32 *)((s8 *)(pvars) + (0x10))) * 0.5f);
    draw_billboard(moby_floats + 4, 0x31, 0x20FF7FU, 1, 0.36f, 0.08f, (*(f32 *)((s8 *)(pvars) + (0x10))) * -0.5f);
    draw_billboard(moby_floats + 4, 0x2F, 0x507F7F7FU, 1, 0.11f, 0.08f, rand_angle_pal());
}
