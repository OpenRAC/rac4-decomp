/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"
extern u32 game_frame_count;
extern s32 color_mix_pal(s32, s32, f32);
extern s32 particle_spawn_attached_sprite(f32 *, s32, u8, s32, s32, s32, s32, s32, f32);

/* Draws the four pulsing glow rings of a pickup, colour and alpha cycling with the frame counter. */
void weapon_pickup_draw_glow_rings(u8 *moby) {
    vu0_q glow_pos;
    s32 i;
    s32 t;
    s32 color;
    s32 alpha;

    glow_pos = vu0_scale_xyz(*(vu0_q *)moby, vu0_const_x(0x3A800000));
    for (i = 0; i < 4; i++) {
        t = 212 - ((s32)((game_frame_count + i * 20) & 0xFF) * 5 + 2) / 6;
        color = color_mix_pal(0x200AD7EC, 0x5AE9F8, fabs_asm(0.5f - (f32)t / 212.0f));
        alpha = *(u8 *)&game_frame_count;
        if (i & 2) {
            alpha = alpha * 2;
        }
        if (i & 1) {
            alpha = 255 - alpha;
        }
        particle_spawn_attached_sprite((f32 *)&glow_pos, color, alpha, 0x35, 1, 2, 0, 0,
                          (2.5f + (f32)i * 0.5f) * (*(f32 *)(moby + 0x70) / ((f32 *)*(u8 **)(moby + 0x24))[9]));
    }
}
