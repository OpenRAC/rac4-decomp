/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u32 lo, hi;
} Pair;

s32 D_0021E538 = 0;
s32 D_0021E53C = 0;
extern Pair D_L00_0021E540[];
extern s32 D_00222350__pal;
extern s32 *D_00222354__pal;
extern void *D_00222358__pal;
extern u8 D_004B1210[];
extern void gs_set_texture(void *context, s32 texture);
extern void gs_set_blend_mode(s32 *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void func_0044E448(s32 *, u64, s32, void *, f32, f32);
extern void draw_buffers_submit_quad(void *p, s32 flags);

static inline u8 *entry(u8 *table, s32 i)
{
    return table + i * 0x20;
}

static inline void draw_quad(Pair c, f32 w, f32 h)
{
    func_0044E448(&D_00222350__pal, (u64)c.hi << 32 | c.lo, 4, D_00222358__pal, w, h);
}

static inline void draw(Pair c, f32 w, f32 h)
{
    draw_quad(c, w, h);
}

// Draw the item's quad: set the texture and blend mode, fill the four colours with D_0021E538, scale
// the size p[0x30] by the fade `fade` = f38 (1 - (1 - fade/0.4)^3 for 0 < fade < 0.4; 1 + fade^3 and (1 + fade)^2 when
// negative), copy 0x20 bytes of entry 3 of D_004B1210 into D_00222358, then draw.
void func_L00_005AE7D0(u8 *screen)
{
    s32 color;
    Pair uv;
    f32 fade;
    f32 height;
    f32 width;
    f32 f;
    f32 s;

    gs_set_texture(&D_00222350__pal, D_0021E53C);
    gs_set_blend_mode(&D_00222350__pal, 5, 1, 1);
    color = D_0021E538;
    D_00222354__pal[0] = color;
    D_00222354__pal[1] = color;
    D_00222354__pal[2] = color;
    D_00222354__pal[3] = color;
    uv = D_L00_0021E540[0];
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
    copy_aligned(D_00222358__pal, entry(D_004B1210, 3), 0x20);
    draw(uv, width, height);
    draw_buffers_submit_quad(&D_00222350__pal, 1);
}
