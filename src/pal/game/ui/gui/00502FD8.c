/* cflags: -ffast-math */
#include "common.h"
#include "pal/points.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Colors {
    u32 c[4];
} Colors;
typedef struct Sprite {
    u32 flags;
    s32 f4;
    s32 f8;
    f32 fC;
    f32 f10;
    u32 f14;
    u32 f18[4];
    f32 f28;
} Sprite;

extern Colors D_00220BA0;
extern f32 ui_screen_width, ui_screen_height;
extern u64 D_002214C0;
extern void points2d_scale(PalPoint2D *points, s32 count, f32 x, f32 y);
extern void points2d_translate(PalPoint2D *points, s32 count, f32 x, f32 y);
extern s32 func_004964C8(void);
extern u64 func_00464FB8(void *h);
extern void func_00499D90(s32 key);
extern s64 func_0045F440(s32);
extern void func_0044B680(const f32 *vertices, u32 color, u64 texture);
extern void func_0044BEA8(f32 *xy, u32 *rgba, u64 tex0);
extern void draw_screen_quad(f32 *xy, u32 *rgba, u64 tex0);

/* Scale the top byte (alpha) of colour c by a. */
#define FADE(c, a) \
    (((s32)(((c) >> 24) * (a)) << 24) | ((c) & 0xFFFFFF))

/* Draw a textured quad scaled to the screen, with optional colours, fade and shadow. */
void func_00502FD8(PalPoint2D *quad, Sprite *sprite)
{
    PalPoint2D q[4];
    Colors colors = D_00220BA0;
    u64 tex = 0;
    s32 alt;
    s32 image;
    u32 shadow;
    f32 sx;
    f32 sy;

    if ((sprite->flags & 2) && sprite->f28 <= 0.001f)
        return;
    alt = 0;
    q[0] = quad[0];
    q[1] = quad[1];
    q[2] = quad[2];
    q[3] = quad[3];
    points2d_scale(q, 4, ui_screen_width, ui_screen_height);
    if (sprite) {
        if (sprite->flags & 1) {
            image = sprite->f8;
            if (image) {
                alt = sprite->f8 == func_004964C8();
                tex = func_00464FB8((void *)image);
                if (tex == D_002214C0) {
                    func_00499D90(sprite->f8);
                    tex = func_00464FB8((void *)image);
                    if (tex == D_002214C0)
                        return;
                }
            } else if (sprite->f4) {
                tex = func_0045F440(sprite->f4);
            }
        }
        if (sprite->flags & 8) {
            colors.c[0] = sprite->f18[0];
            colors.c[1] = sprite->f18[1];
            colors.c[2] = sprite->f18[2];
            colors.c[3] = sprite->f18[3];
        }
        shadow = sprite->f14;
        if ((sprite->flags & 2) && sprite->f28 < 0.999f) {
            sprite->f28 = sprite->f28 < 1.0f ? sprite->f28 : 1.0f;
            sprite->f28 = sprite->f28 > 0.0f ? sprite->f28 : 0.0f;
            colors.c[0] = FADE(colors.c[0], sprite->f28);
            colors.c[1] = FADE(colors.c[1], sprite->f28);
            colors.c[2] = FADE(colors.c[2], sprite->f28);
            colors.c[3] = FADE(colors.c[3], sprite->f28);
            shadow = FADE(shadow, sprite->f28);
        }
        if ((sprite->flags & 4) && (shadow >> 24)) {
            sx = sprite->fC * ui_screen_width;
            sy = sprite->f10 * ui_screen_height;
            points2d_translate(q, 4, sx, sy);
            func_0044B680((f32 *)q, shadow, tex);
            points2d_translate(q, 4, -sx, -sy);
        }
    }
    if (alt)
        func_0044BEA8((f32 *)q, colors.c, tex);
    else
        draw_screen_quad((f32 *)q, colors.c, tex);
}
