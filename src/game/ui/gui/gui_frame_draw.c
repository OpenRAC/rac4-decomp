#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { u32 c0, c1, c2, c3; } Colors;

extern void func_0050C368(void *, void *);
extern void clamp_f32_in_place(f32 *p, f32 lo, f32 hi);
extern void draw_gradient_rect(s32 x1, s32 y1, s32 x2, s32 y2, u32 upper, Colors colors);
extern f32 ui_screen_width;
extern f32 ui_screen_height;

typedef struct {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    s32 f10;
    s32 f14;
} Type2;

typedef struct Type1 Type1;
typedef struct {
    char _p0[0x28];
    void (*f28)(Type1 *, s32, Type2 *, s32);
} Type3;

struct Type1 {
    char _p0[0x8];
    Type3 *f8;
    u32 fC;
    char _p10[0x14];
    f32 f24;
    f32 f28;
    char _p2C[0x4];
    u32 f30;
    u32 f34;
    char _p38[0x8];
    f32 f40;
    f32 f44;
};

static inline u64 bit_of(u64 x, s32 n) {
    return (x >> n) & 1;
}

static inline Colors same_colors(u32 color) {
    return (Colors){ color, color, color, color };
}

static inline void fill(Colors colors, f32 x0, f32 y0, f32 x1, f32 y1) {
    draw_gradient_rect((s32)(x0 * ui_screen_width), (s32)(y0 * ui_screen_height), (s32)(x1 * ui_screen_width), (s32)(y1 * ui_screen_height), 0xFFFFF0, colors);
}

/* Draws the four edges of a frame round the object's rect, each with an optional shadow pass, alpha scaled by alpha. */
void gui_frame_draw(Type1 *element, s32 arg1, f32 alpha) {
    Type2 rect;
    u32 color;
    u32 shadow;

    rect.x0 = 0.0f;
    rect.y0 = 0.0f;
    rect.x1 = 1.0f;
    rect.y1 = 1.0f;
    rect.f10 = 0;
    rect.f14 = 0;
    element->f8->f28(element, arg1, &rect, 1);
    func_0050C368(element, &rect);
    color = element->f30;
    shadow = element->f34;
    if (alpha < 0.999f) {
        shadow = (color & 0xFFFFFF) | ((s32)((f32)(color >> 24) * alpha) << 24);
        color = (color & 0xFFFFFF) | ((s32)((f32)(color >> 24) * alpha) << 24);
    }
    {
        f32 x0 = rect.x0;
        f32 y0 = rect.y0 + element->f44;
        f32 x1 = rect.x0 + element->f40;
        f32 y1 = rect.y1 - element->f44;
        clamp_f32_in_place(&y0, rect.y0, rect.y1);
        clamp_f32_in_place(&x1, rect.x0, rect.x1);
        clamp_f32_in_place(&y1, rect.y0, rect.y1);
        if (bit_of(element->fC, 6)) {
            f32 dx = element->f24;
            f32 dy = element->f28;
            fill(same_colors(shadow), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill(same_colors(color), x0, y0, x1, y1);
    }
    {
        f32 x0 = rect.x1 - element->f40;
        f32 y0 = rect.y0 + element->f44;
        f32 x1 = rect.x1;
        f32 y1 = rect.y1 - element->f44;
        clamp_f32_in_place(&y0, rect.y0, rect.y1);
        clamp_f32_in_place(&x0, rect.x0, rect.x1);
        clamp_f32_in_place(&y1, rect.y0, rect.y1);
        if (bit_of(element->fC, 6)) {
            f32 dx = element->f24;
            f32 dy = element->f28;
            fill(same_colors(shadow), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill(same_colors(color), x0, y0, x1, y1);
    }
    {
        f32 x0 = rect.x0;
        f32 y0 = rect.y0;
        f32 x1 = rect.x1;
        f32 y1 = rect.y0 + element->f44;
        clamp_f32_in_place(&y1, rect.y0, rect.y1);
        if (bit_of(element->fC, 6)) {
            f32 dx = element->f24;
            f32 dy = element->f28;
            fill(same_colors(shadow), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill(same_colors(color), x0, y0, x1, y1);
    }
    {
        f32 x0 = rect.x0;
        f32 y0 = rect.y1 - element->f44;
        f32 x1 = rect.x1;
        f32 y1 = rect.y1;
        clamp_f32_in_place(&y0, rect.y0, rect.y1);
        if (bit_of(element->fC, 6)) {
            f32 dx = element->f24;
            f32 dy = element->f28;
            fill(same_colors(shadow), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill(same_colors(color), x0, y0, x1, y1);
    }
}
