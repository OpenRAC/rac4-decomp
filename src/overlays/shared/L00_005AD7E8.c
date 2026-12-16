/* cflags: @divpad */
#include "common.h"

typedef struct {
    u32 lo, hi;
} Pair;

s32 D_0021E4B8 = 0;
s32 D_0021E4BC = 0;
extern Pair D_0021E4C0[];
extern s32 D_00222250;
extern s32 *D_00222254;
extern void *D_00222258;
extern u8 D_004B1210[];
extern void func_0044D538(void *context, s32 texture);
extern void func_0044D2B8(s32 *, s32, s32, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_0044DDA0(s32 *, u64, s32, void *, f32, f32);
extern void func_0044DAB0(void *p, s32 flags);

static inline u8 *entry(u8 *table, s32 i)
{
    return table + i * 0x20;
}

static inline void draw_quad(Pair c, f32 w, f32 h)
{
    func_0044DDA0(&D_00222250, (u64)c.hi << 32 | c.lo, 4, D_00222258, w, h);
}

static inline void draw(Pair c, f32 w, f32 h)
{
    draw_quad(c, w, h);
}

// Draw the item's quad: set the texture and blend mode, fill the four colours with D_0021E4B8, scale
// the size p[0x30] by the fade t = f38 (1 - (1 - t/0.4)^3 for 0 < t < 0.4; 1 + t^3 and (1 + t)^2 when
// negative), copy 0x20 bytes of entry 3 of D_004B1210 into D_00222358, then draw.
void func_L00_005AD7E8(u8 *p)
{
    s32 color;
    Pair uv;
    f32 t;
    f32 h;
    f32 w;
    f32 f;
    f32 s;

    func_0044D538(&D_00222250, D_0021E4BC);
    func_0044D2B8(&D_00222250, 5, 1, 1);
    color = D_0021E4B8;
    D_00222254[0] = color;
    D_00222254[1] = color;
    D_00222254[2] = color;
    D_00222254[3] = color;
    uv = D_0021E4C0[0];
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
    func_00453718(D_00222258, entry(D_004B1210, 3), 0x20);
    draw(uv, w, h);
    func_0044DAB0(&D_00222250, 1);
}
