/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u32 lo, hi;
} Pair;

s32 scene_screen_flash_color = 0;
s32 scene_screen_flash_texture = 0;
extern Pair scene_screen_flash_center_uv[];
extern s32 quad_draw_context_full;
extern s32 *D_00222354__pal;
extern void *D_00222358__pal;
extern u8 quad_texcoord_sets[];
extern void gs_set_texture(void *context, s32 texture);
extern void gs_set_blend_mode(s32 *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void points_scale_about_center(s32 *, u64, s32, void *, f32, f32);
extern void draw_buffers_submit_quad(void *p, s32 flags);

static inline u8 *entry(u8 *table, s32 i)
{
    return table + i * 0x20;
}

static inline void draw_quad(Pair c, f32 w, f32 h)
{
    points_scale_about_center(&quad_draw_context_full, (u64)c.hi << 32 | c.lo, 4, D_00222358__pal, w, h);
}

static inline void draw(Pair c, f32 w, f32 h)
{
    draw_quad(c, w, h);
}

// Draw the item's quad: set the texture and blend mode, fill the four colours with `scene_screen_flash_color`, scale
// the size p[0x30] by the fade `fade` = f38 (1 - (1 - fade/0.4)^3 for 0 < fade < 0.4; 1 + fade^3 and (1 + fade)^2 when
// negative), copy 0x20 bytes of entry 3 of `quad_texcoord_sets` into D_00222358, then draw.
void scene_screen_draw_flash(u8 *screen)
{
    s32 color;
    Pair uv;
    f32 fade;
    f32 height;
    f32 width;
    f32 f;
    f32 s;

    gs_set_texture(&quad_draw_context_full, scene_screen_flash_texture);
    gs_set_blend_mode(&quad_draw_context_full, 5, 1, 1);
    color = scene_screen_flash_color;
    D_00222354__pal[0] = color;
    D_00222354__pal[1] = color;
    D_00222354__pal[2] = color;
    D_00222354__pal[3] = color;
    uv = scene_screen_flash_center_uv[0];
    fade = *(f32 *)(screen + 0x38);
    width = height = screen[0x30];
    if (fade != 0.0f) {
        if (fade > 0.0f) {
            if (fade < 0.4f) {
                f = 1.0f - fade / 0.4f;
                f = 1.0f - f * f * f;
                width = height = height * f;
            }
        } else {
            s = fade * fade * fade + 1.0f;
            width = height * s;
            s = fade + 1.0f;
            height = height * (s * s);
        }
    }
    copy_aligned(D_00222358__pal, entry(quad_texcoord_sets, 3), 0x20);
    draw(uv, width, height);
    draw_buffers_submit_quad(&quad_draw_context_full, 1);
}
