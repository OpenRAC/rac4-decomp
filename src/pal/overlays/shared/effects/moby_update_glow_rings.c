/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 alpha;
    u8 pad9[3];
    f32 size;
    vu0_q position;
} Glow;

typedef struct {
    u8 pad0[0x20];
    Glow *glow[4];
} Vars;

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} Model;

typedef struct {
    vu0_q position;
    u8 pad10[0x14];
    Model *model;
    u8 pad28[8];
    u8 f30;
    u8 f31;
    u8 pad32[0x3E];
    f32 scale;
    u8 pad74[0x38];
    Vars *vars;
} Moby;

extern u32 game_frame_count;
f32 moby_glow_ring_base_size = 2.5f;
f32 moby_glow_ring_size_step = 0.5f;
s32 moby_glow_ring_sprite_style = 1;
s32 moby_glow_ring_texture = 0x35;
extern s32 color_mix_pal(s32, s32, f32);
extern Glow *particle_spawn_attached_sprite(vu0_q *, s32, u8, s32, s32, s32, s32, s32, f32);

static __inline__ void set_color(s32 *out, s32 color) {
    *out = color;
}

static __inline__ void set_place(vu0_q *out, vu0_q place) {
    *out = place;
}

/* Draws the four pulsing glow rings around an object: spawns the ones that are missing and updates the others. */
void moby_update_glow_rings(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q position;
    s32 i;

    position = vu0_scale_xyz(moby->position, vu0_const_x(0x3A800000));
    if (moby->f31 != 0) {
        for (i = 0; i < 4; i++) {
            s32 phase = (game_frame_count + i * 20) & 0xFF;
            s32 t = 212 - (phase * 5 + 2) / 6;
            s32 color = color_mix_pal(0x200AD7EC, 0x5AE9F8, fabs_asm(0.5f - (f32)t / 212.0f));
            s32 alpha = *(u8 *)&game_frame_count;
            f32 scale;
            Glow *glow;

            if (i & 2) {
                alpha = alpha * 2;
            }
            if (i & 1) {
                alpha = 255 - alpha;
            }
            scale = moby->scale / moby->model->scale;
            glow = vars->glow[i];
            if (glow != NULL) {
                set_place(&glow->position, position);
                set_color(&glow->color, color);
                glow->alpha = alpha;
                glow->size = (moby_glow_ring_base_size + i * moby_glow_ring_size_step) * scale * 210000.0f;
            } else {
                vars->glow[i] = particle_spawn_attached_sprite(&position, color, alpha, moby_glow_ring_texture, moby_glow_ring_sprite_style, -1, 0, 0,
                                                  (moby_glow_ring_base_size + i * moby_glow_ring_size_step) * scale);
            }
        }
        moby->f30 = 0xFF;
    }
}
