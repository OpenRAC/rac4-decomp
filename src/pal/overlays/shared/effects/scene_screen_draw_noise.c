#include "vu0.h"
#include "pal/object_callback.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[8];
    s32 texture;
    u32 color;
    s32 blend;
} Material;

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    void *model;
    void *matrices;
    void *data;
    void *extra;
    u8 flags;
    u8 flash;
    u8 pad12[2];
    f32 scale;
    s32 count;
} DrawState;

/* Default amplitude, base alpha, grey, UV scale and flash settings. */
s32 scene_screen_noise_alpha_amplitude = 70;
s32 scene_screen_noise_alpha_base = 20;
s32 scene_screen_noise_grey_level = 80;
s32 scene_screen_noise_texcoord_scale = 3;
s32 scene_screen_noise_flash_alpha_min = 64;
s32 scene_screen_noise_flash_alpha_range = 128;
s32 scene_screen_noise_flash_grey_level = 255;

extern Material *scene_screen_noise_picture_l00;
/* Consecutive matrix, color and UV slots of the draw context. */
extern vu0_q *D_L00_00222350;
extern s32 *quad_colors;
extern f32 *D_L00_00222358;
extern DrawState D_0022C790[];
extern s32 scene_noise_pulse_angle[];
extern vu0_q D_0022C750[4];
extern u8 quad_texcoord_sets[];
extern void gs_set_texture_pal(void *context, s32 texture);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void draw_buffers_submit_quad_pal(void *context, s32 flags);
extern s32 rand_below_pal(s32 limit);
extern f32 rand_range_pal(f32 low, f32 high);
extern f32 angle_wrap_floor(f32 angle);
extern f32 math_sin(f32 angle);

/* Draw a quad with a varying alpha and a random offset into one of eight UV patterns. */
void scene_screen_draw_noise(void *object)
{
    u32 rgba;
    s32 base, amp, grey;
    u32 color;
    f32 level, scale, u0, v0;
    TexCoord *src;
    s32 i, j;

    (void)object;
    gs_set_texture_pal(&D_L00_00222350, scene_screen_noise_picture_l00->texture);
    gs_set_blend_mode(&D_L00_00222350, scene_screen_noise_picture_l00->blend, 1, 1);
    rgba = scene_screen_noise_picture_l00->color;
    if (rgba != 0) {
        amp = rgba >> 24;
        base = (rgba >> 16) & 0xFF;
        grey = rgba & 0xFF;
    } else {
        amp = scene_screen_noise_alpha_amplitude;
        base = scene_screen_noise_alpha_base;
        grey = scene_screen_noise_grey_level;
    }
    if (D_0022C790[0].flash) {
        color = ((u32)(scene_screen_noise_flash_alpha_min + rand_below_pal(scene_screen_noise_flash_alpha_range)) << 24)
              | (scene_screen_noise_flash_grey_level << 16) | (scene_screen_noise_flash_grey_level << 8) | scene_screen_noise_flash_grey_level;
    } else {
        level = math_sin(angle_wrap_floor(scene_noise_pulse_angle[0] * 0.0174532924f));
        level = amp * fabs_asm(level) + base;
        color = ((u32)((s32)level + rand_below_pal(base)) << 24)
              | (grey << 16) | (grey << 8) | grey;
    }
    quad_colors[0] = color;
    quad_colors[1] = color;
    quad_colors[2] = color;
    quad_colors[3] = color;

    scale = scene_screen_noise_texcoord_scale;
    u0 = rand_range_pal(0.0f, 1.0f);
    v0 = rand_range_pal(0.0f, 1.0f);
    src = (TexCoord *)(quad_texcoord_sets + rand_below_pal(8) * 0x20);
    for (i = 0; i < 4; i++) {
        D_L00_00222358[i * 2] = src->u * scale + u0;
        D_L00_00222358[i * 2 + 1] = src->v * scale + v0;
        src++;
    }
    for (j = 0; j < 4; j++)
        D_L00_00222350[j] = D_0022C750[j];

    draw_buffers_submit_quad_pal(&D_L00_00222350, 1);
}
