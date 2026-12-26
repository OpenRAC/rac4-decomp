#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

/* PAL donor: src/pal/overlays/shared/render/screen_layer_build.c (4e2a09e9). */

typedef struct LayerSettings {
    u8 pad0[0x8D];
    u8 x8D;
} LayerSettings;

typedef union LayerColor {
    s32 w;
    u8 c[4];
} LayerColor;

typedef struct Rect {
    f32 v[8];
} Rect;

typedef struct Pair {
    u32 lo, hi;
} Pair;

typedef struct Vec2 {
    f32 x;
    f32 y;
} Vec2;

extern LayerSettings screen_layer_settings;
/* Initial value from level 00; each level sharing this code holds its own pointer here. */
LayerSettings *active_screen_layer_settings __attribute__((weak)) = &screen_layer_settings;
extern s32 sky_layer_colors[2];
extern f32 screen_layer_fade;
extern Vec2 screen_layer_positions[1];
extern f32 screen_layer_roll_angle;

extern s32 color_mix(s32, s32, f32);
extern void screen_layer_move_tiles(s32, Pair *, Pair *, LayerColor *);
extern f32 screen_layer_inset(s32);
/* Packed EABI view of the two Vec2 arguments. The callee stores a0 and a1
 * as doublewords and reads the four coordinates at offsets 0, 4, 16, 20. */
extern void quad_build_corners_level(u64 a, u64 b, f32 *out, f32 sx, f32 sy, f32 inset, f32 angle, s32 scaled);

/* Builds the rectangle of one of a layer's two parts from its two points. */
static inline void draw_part(Pair *a, Pair b, Rect *rect, s32 arg3, s32 idx, f32 scale) {
    quad_build_corners_level((u64)a->hi << 32 | a->lo, (u64)b.hi << 32 | b.lo, rect->v, screen_layer_positions[idx].x,
                      screen_layer_positions[idx].y, scale, screen_layer_roll_angle, arg3);
}

/* Prepares background layer idx: picks its color (layer 1 is faded by `screen_layer_fade` and skipped at
   0), moves its two scrolling parts and builds the rectangle of each. Returns 1 when the layer
   is to be drawn. */
s32 screen_layer_build(s32 layer, LayerColor *colors, Rect *rects, s32 scaled) {
    Pair first[2];
    Pair second[2];
    Pair a;
    f32 inset;
    s32 color = sky_layer_colors[layer];

    if (layer == 1) {
        f32 fade = screen_layer_fade;

        if (fade == 0.0f) {
            return 0;
        }
        if (active_screen_layer_settings->x8D != 0) {
            color = color_mix(color & 0xFF000000, color, fade);
        } else {
            color = color_mix(color & 0x00FFFFFF, color, fade);
        }
    }
    colors[0].w = color;
    colors[1].w = color;
    screen_layer_move_tiles(layer, first, second, colors);
    inset = screen_layer_inset(layer);
    a = first[0];
    draw_part(&a, second[0], rects, scaled, layer, inset);
    a = first[1];
    draw_part(&a, second[1], rects + 1, scaled, layer, inset);
    return 1;
}
