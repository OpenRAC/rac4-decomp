/* cflags: @divpad */
#include "common.h"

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
extern void func_0044D538(void *context, s32 texture);
extern void func_0044D960(s32 *, s32, s32, s32);
extern void func_00453F30(void *, const void *, u32);
extern void func_0044E448(s32 *, u64, s32, void *, f32, f32);
extern void func_0044DAB0(void *p, s32 flags);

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
// the size p[0x30] by the fade t = f38 (1 - (1 - t/0.4)^3 for 0 < t < 0.4; 1 + t^3 and (1 + t)^2 when
// negative), copy 0x20 bytes of entry 3 of D_004B1210 into D_00222358, then draw.
void func_L00_005AE7D0(u8 *p)
{
    s32 color;
    Pair uv;
    f32 t;
    f32 h;
    f32 w;
    f32 f;
    f32 s;

    func_0044D538(&D_00222350__pal, D_0021E53C);
    func_0044D960(&D_00222350__pal, 5, 1, 1);
    color = D_0021E538;
    D_00222354__pal[0] = color;
    D_00222354__pal[1] = color;
    D_00222354__pal[2] = color;
    D_00222354__pal[3] = color;
    uv = D_L00_0021E540[0];
    t = *(f32 *)(p + 0x38);
    w = h = p[0x30];
    if (t != 0.0f) {
        if (t > 0.0f) {
            if (t < 0.4f) {
                f = 1.0f - t / 0.4f;
                f = 1.0f - f * f * f;
                w = h = h * f;
            }
        } else {
            s = t * t * t + 1.0f;
            w = h * s;
            s = t + 1.0f;
            h = h * (s * s);
        }
    }
    func_00453F30(D_00222358__pal, entry(D_004B1210, 3), 0x20);
    draw(uv, w, h);
    func_0044DAB0(&D_00222350__pal, 1);
}
