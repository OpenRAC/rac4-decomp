#include "common.h"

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

extern LayerSettings D_004CD750;
/* Initial value from level 00; each level sharing this code holds its own pointer here. */
LayerSettings *D_002203B4 __attribute__((weak)) = &D_004CD750;
extern s32 D_00223208[2];
extern f32 D_00223214;
extern Vec2 D_00223198__pal[1];
extern f32 D_002231B8;

extern s32 func_00454480(s32, s32, f32);
extern void func_L00_0068EDF0(s32, Pair *, Pair *, LayerColor *);
extern f32 func_L00_0068F178(s32);
/* Packed EABI view of the two Vec2 arguments. The callee stores a0 and a1
 * as doublewords and reads the four coordinates at offsets 0, 4, 16, 20. */
extern void func_L00_0068C2D0__pal(u64 a, u64 b, f32 *out, f32 sx, f32 sy, f32 inset, f32 angle, s32 scaled);

static inline void draw_part(Pair *a, Pair b, Rect *rect, s32 arg3, s32 idx, f32 scale) {
    func_L00_0068C2D0__pal((u64)a->hi << 32 | a->lo, (u64)b.hi << 32 | b.lo, rect->v, D_00223198__pal[idx].x,
                      D_00223198__pal[idx].y, scale, D_002231B8, arg3);
}

/* Prepares background layer idx: picks its color (layer 1 is faded by D_00223214 and skipped at
   0), moves its two scrolling parts and builds the rectangle of each. Returns 1 when the layer
   is to be drawn. */
s32 func_L00_0068F4E8(s32 layer, LayerColor *colors, Rect *rects, s32 scaled) {
    Pair first[2];
    Pair second[2];
    Pair a;
    f32 inset;
    s32 color = D_00223208[layer];

    if (layer == 1) {
        f32 fade = D_00223214;

        if (fade == 0.0f) {
            return 0;
        }
        if (D_002203B4->x8D != 0) {
            color = func_00454480(color & 0xFF000000, color, fade);
        } else {
            color = func_00454480(color & 0x00FFFFFF, color, fade);
        }
    }
    colors[0].w = color;
    colors[1].w = color;
    func_L00_0068EDF0(layer, first, second, colors);
    inset = func_L00_0068F178(layer);
    a = first[0];
    draw_part(&a, second[0], rects, scaled, layer, inset);
    a = first[1];
    draw_part(&a, second[1], rects + 1, scaled, layer, inset);
    return 1;
}
