/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct { s32 a, b; } Colors;
extern Colors pickup_sparkle_colors[];
extern s32 game_frame_count;
f32 pickup_sparkle_base_size = 1.25f;
f32 pickup_sparkle_size_step = 0.5f;
s32 pickup_sparkle_style = 1;
s32 pickup_sparkle_texture = 0x35;
extern s32 pickup_gives_weapon(void *);
extern s32 pickup_is_variable_weapon(void *);
extern s32 color_mix_pal(s32, s32, f32);
extern s32 particle_spawn_attached_sprite(void *, s32, u8, s32, s32, s32, s32, s32, f32);

/* Draws four rotating sparkles around a structure. */
void pickup_sparkles_draw(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    Colors *colors;
    vu0_q centre;
    vu0_q offset;
    s32 i;

    if (pickup_gives_weapon(moby)) {
        colors = &pickup_sparkle_colors[*(s32 *)(vars + 0xEC)];
    } else {
        if (!pickup_is_variable_weapon(moby)) {
            return;
        }
        colors = &pickup_sparkle_colors[*(s32 *)(vars + 0xF0)];
    }
    if (*(vu0_q **)(vars + 0xE8) != 0) {
        centre = vu0_scale_xyz(**(vu0_q **)(vars + 0xE8), vu0_const_x(0x3A800000));
    } else {
        offset = *(vu0_q *)(moby + 0xE0);
        offset = vu0_resize_at(&offset, 0.75f);
        centre = vu0_add_xyz(*(vu0_q *)(moby + 0x10), offset);
    }
    for (i = 0; i < 4; i++) {
        s32 col;
        s32 a;
        f32 d;

        d = 0.5f - (f32)(0xD4 - (((game_frame_count + i * 0x14) & 0xFF) * 5 + 2) / 6) / 212.0f;
        d = fabs_asm(d);
        col = color_mix_pal(colors->a, colors->b, d);
        a = (u8)game_frame_count;
        if (i & 2) {
            a <<= 1;
        }
        if (i & 1) {
            a = 0xFF - a;
        }
        particle_spawn_attached_sprite(&centre, col, a, pickup_sparkle_texture, pickup_sparkle_style, 2, 0, 0,
                          (pickup_sparkle_base_size + (f32)i * pickup_sparkle_size_step) * (*(f32 *)(moby + 0x70) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24)));
    }
}
