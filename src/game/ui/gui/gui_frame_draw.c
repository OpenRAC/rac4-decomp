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
} GuiRect;

typedef struct GuiFrame GuiFrame;
typedef struct {
    char _p0[0x28];
    void (*get_rect)(GuiFrame *, s32, GuiRect *, s32);
} GuiElementVtable;

struct GuiFrame {
    char _p0[0x8];
    GuiElementVtable *vtable;
    u32 flags;
    char _p10[0x14];
    f32 shadow_offset_x;
    f32 shadow_offset_y;
    char _p2C[0x4];
    u32 color;
    u32 shadow_color;
    char _p38[0x8];
    f32 edge_width;
    f32 edge_height;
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
void gui_frame_draw(GuiFrame *element, s32 arg1, f32 alpha) {
    GuiRect rect;
    u32 color;
    u32 shadow;

    rect.x0 = 0.0f;
    rect.y0 = 0.0f;
    rect.x1 = 1.0f;
    rect.y1 = 1.0f;
    rect.f10 = 0;
    rect.f14 = 0;
    element->vtable->get_rect(element, arg1, &rect, 1);
    func_0050C368(element, &rect);
    color = element->color;
    shadow = element->shadow_color;
    if (alpha < 0.999f) {
        shadow = (color & 0xFFFFFF) | ((s32)((f32)(color >> 24) * alpha) << 24);
        color = (color & 0xFFFFFF) | ((s32)((f32)(color >> 24) * alpha) << 24);
    }
    {
        f32 x0 = rect.x0;
        f32 y0 = rect.y0 + element->edge_height;
        f32 x1 = rect.x0 + element->edge_width;
        f32 y1 = rect.y1 - element->edge_height;
        clamp_f32_in_place(&y0, rect.y0, rect.y1);
        clamp_f32_in_place(&x1, rect.x0, rect.x1);
        clamp_f32_in_place(&y1, rect.y0, rect.y1);
        if (bit_of(element->flags, 6)) {
            f32 dx = element->shadow_offset_x;
            f32 dy = element->shadow_offset_y;
            fill(same_colors(shadow), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill(same_colors(color), x0, y0, x1, y1);
    }
    {
        f32 x0 = rect.x1 - element->edge_width;
        f32 y0 = rect.y0 + element->edge_height;
        f32 x1 = rect.x1;
        f32 y1 = rect.y1 - element->edge_height;
        clamp_f32_in_place(&y0, rect.y0, rect.y1);
        clamp_f32_in_place(&x0, rect.x0, rect.x1);
        clamp_f32_in_place(&y1, rect.y0, rect.y1);
        if (bit_of(element->flags, 6)) {
            f32 dx = element->shadow_offset_x;
            f32 dy = element->shadow_offset_y;
            fill(same_colors(shadow), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill(same_colors(color), x0, y0, x1, y1);
    }
    {
        f32 x0 = rect.x0;
        f32 y0 = rect.y0;
        f32 x1 = rect.x1;
        f32 y1 = rect.y0 + element->edge_height;
        clamp_f32_in_place(&y1, rect.y0, rect.y1);
        if (bit_of(element->flags, 6)) {
            f32 dx = element->shadow_offset_x;
            f32 dy = element->shadow_offset_y;
            fill(same_colors(shadow), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill(same_colors(color), x0, y0, x1, y1);
    }
    {
        f32 x0 = rect.x0;
        f32 y0 = rect.y1 - element->edge_height;
        f32 x1 = rect.x1;
        f32 y1 = rect.y1;
        clamp_f32_in_place(&y0, rect.y0, rect.y1);
        if (bit_of(element->flags, 6)) {
            f32 dx = element->shadow_offset_x;
            f32 dy = element->shadow_offset_y;
            fill(same_colors(shadow), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill(same_colors(color), x0, y0, x1, y1);
    }
}
