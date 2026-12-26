/* cflags: -mvu0-use-vf0-vf12 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[4];
    u32 colour;
    u8 opacity;
    u8 pad9[3];
    f32 size;
    vu0_q position;
} Sprite;
typedef struct { s32 item; u8 *glow; u8 pad8[0x28]; Sprite *sprites[4]; } ItemStandVars;
typedef struct { s32 f0; s32 f4; s32 f8; } GlowColors;

extern u32 game_frame_count;
f32 item_stand_glow_base_size[1] = {1.25f};
f32 item_stand_glow_size_step[1] = {0.5f};
s32 D_00221994 = 1;
s32 D_00221998 = 0x35;
extern s32 item_stand_has_item_pal(u8 *);
extern s32 item_stand_get_weapon_id_pal(s32);
extern GlowColors *item_stand_style_find(s32);
extern s32 color_mix_pal(s32, s32, f32);
extern Sprite *particle_spawn_attached_sprite(const vu0_q *, u32, u8, s32, s32, s32, s32, s32, f32);

/* A number of 60 Hz frames in 50 Hz frames. */
static __inline__ s32 frames_50(s32 n) {
    return (n * 5 + 2) / 6;
}

/* Draws the four pulsing glow sprites of a pickup, either at its attached object or above it. */
void item_stand_glow_draw(u8 *moby) {
    ItemStandVars *vars = *(ItemStandVars **)(moby + 0xAC);
    GlowColors *colours;
    vu0_q saved[2];
    vu0_q centre;
    s32 key;
    s32 i;
    s32 t;
    s32 color;
    s32 alpha;
    f32 scale;

    if (!item_stand_has_item_pal(moby)) {
        return;
    }
    if (vars->glow && !vars->glow[0x31]) {
        return;
    }
    key = item_stand_get_weapon_id_pal(vars->item);
    if (!key) {
        return;
    }
    colours = item_stand_style_find(key);
    if (vars->glow) {
        centre = vu0_scale_xyz(*(vu0_q *)vars->glow, vu0_const_x(0x3A800000));
    } else {
        vu0_q up = vu0_resize_in(*(vu0_q *)(moby + 0xE0), 0.75f, saved);
        centre = vu0_add_xyz(*(vu0_q *)(moby + 0x10), up);
    }
    for (i = 0; i < 4; i++) {
        t = 212 - frames_50((game_frame_count + i * 20) & 0xFF);
        color = color_mix_pal(colours->f0, colours->f4, fabs_asm(0.5f - (f32)t / 212.0f));
        alpha = *(u8 *)&game_frame_count;
        if (i & 2) {
            alpha = alpha * 2;
        }
        if (i & 1) {
            alpha = 255 - alpha;
        }
        scale = 2.0f;
        if (vars->glow) {
            scale = *(f32 *)(vars->glow + 0x70) / ((f32 *)*(u8 **)(vars->glow + 0x24))[9];
        }
        if (vars->sprites[i]) {
            Sprite *sprite = vars->sprites[i];
            sprite->colour = color;
            sprite->position = centre;
            sprite->opacity = alpha;
            sprite->size = (item_stand_glow_base_size[0] + (f32)i * item_stand_glow_size_step[0]) * scale * 210000.0f;
        } else {
            vars->sprites[i] = particle_spawn_attached_sprite(&centre, color, alpha, D_00221998, D_00221994, -1, 0, 0,
                                                 (item_stand_glow_base_size[0] + (f32)i * item_stand_glow_size_step[0]) * scale);
        }
    }
    moby[0x30] = 0xFF;
}
