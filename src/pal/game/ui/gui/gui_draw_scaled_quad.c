/* cflags: -ffast-math */
#include "common.h"
#include "pal/points.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Colors {
    u32 c[4];
} Colors;
typedef struct GuiSprite {
    u32 flags;
    s32 texture_id;
    s32 image_buffer;
    f32 width;
    f32 height;
    u32 shadow_color;
    u32 colors[4];
    f32 fade;
} GuiSprite;

extern Colors gui_default_quad_colors;
extern f32 ui_screen_width, ui_screen_height;
extern u64 D_002214C0;
extern void points2d_scale(PalPoint2D *points, s32 count, f32 x, f32 y);
extern void points2d_translate(PalPoint2D *points, s32 count, f32 x, f32 y);
extern s32 hud_image_buffer_get_upper_ntsc(void);
extern u64 pif_texture_register(void *h);
extern void asset_cache_reload(s32 key);
extern s64 hud_texture_get_tex0(s32);
extern void draw_screen_quad_solid_ntsc(const f32 *vertices, u32 color, u64 texture);
extern void draw_screen_quad_strips(f32 *xy, u32 *rgba, u64 tex0);
extern void draw_screen_quad(f32 *xy, u32 *rgba, u64 tex0);

/* Scale the top byte (alpha) of colour c by a. */
#define FADE(c, a) \
    (((s32)(((c) >> 24) * (a)) << 24) | ((c) & 0xFFFFFF))

/* Draw a textured quad scaled to the screen, with optional colours, fade and shadow. */
void gui_draw_scaled_quad(PalPoint2D *quad, GuiSprite *sprite)
{
    PalPoint2D q[4];
    Colors colors = gui_default_quad_colors;
    u64 tex = 0;
    s32 alt;
    s32 image;
    u32 shadow;
    f32 sx;
    f32 sy;

    if ((sprite->flags & 2) && sprite->fade <= 0.001f)
        return;
    alt = 0;
    q[0] = quad[0];
    q[1] = quad[1];
    q[2] = quad[2];
    q[3] = quad[3];
    points2d_scale(q, 4, ui_screen_width, ui_screen_height);
    if (sprite) {
        if (sprite->flags & 1) {
            image = sprite->image_buffer;
            if (image) {
                alt = sprite->image_buffer == hud_image_buffer_get_upper_ntsc();
                tex = pif_texture_register((void *)image);
                if (tex == D_002214C0) {
                    asset_cache_reload(sprite->image_buffer);
                    tex = pif_texture_register((void *)image);
                    if (tex == D_002214C0)
                        return;
                }
            } else if (sprite->texture_id) {
                tex = hud_texture_get_tex0(sprite->texture_id);
            }
        }
        if (sprite->flags & 8) {
            colors.c[0] = sprite->colors[0];
            colors.c[1] = sprite->colors[1];
            colors.c[2] = sprite->colors[2];
            colors.c[3] = sprite->colors[3];
        }
        shadow = sprite->shadow_color;
        if ((sprite->flags & 2) && sprite->fade < 0.999f) {
            sprite->fade = sprite->fade < 1.0f ? sprite->fade : 1.0f;
            sprite->fade = sprite->fade > 0.0f ? sprite->fade : 0.0f;
            colors.c[0] = FADE(colors.c[0], sprite->fade);
            colors.c[1] = FADE(colors.c[1], sprite->fade);
            colors.c[2] = FADE(colors.c[2], sprite->fade);
            colors.c[3] = FADE(colors.c[3], sprite->fade);
            shadow = FADE(shadow, sprite->fade);
        }
        if ((sprite->flags & 4) && (shadow >> 24)) {
            sx = sprite->width * ui_screen_width;
            sy = sprite->height * ui_screen_height;
            points2d_translate(q, 4, sx, sy);
            draw_screen_quad_solid_ntsc((f32 *)q, shadow, tex);
            points2d_translate(q, 4, -sx, -sy);
        }
    }
    if (alt)
        draw_screen_quad_strips((f32 *)q, colors.c, tex);
    else
        draw_screen_quad((f32 *)q, colors.c, tex);
}
