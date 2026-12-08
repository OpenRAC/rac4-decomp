/* Not matched: PAL SCES_532.85.
 * BYTES 11/736 (11 words differ).
 * In the inlined kerning loop the pointer and the `more` flag sit in swapped
 * registers ($a0/$v1) and one addu has its operands reversed; the rest matches.
 * Reproduce: python3 tools/check_func.py --version pal func_00454F98 nonmatching/pal/game/func_00454F98.c --diff
 */
#include "common.h"

typedef struct {
    u32 first;
    u32 metrics;
} Glyph;

typedef struct {
    s16 glyph;
    s8 adjust;
    u8 last;
} Kern;

extern Glyph *D_0021DF14;
extern Kern *D_0021DF18;
u8 D_0021ED58 = 0;
extern s32 func_00454258(u8 *arg0, s32 arg1, s32 *arg2);

/* Adjustment of the kerning list k for the following glyph, 0 when it has none. */
static inline s32 func_00454F98_kern(Kern *k, s32 glyph)
{
    s32 value = 0;

    if (k != 0) {
        s32 i = 0;
        s32 more = 1;

        while (more) {
            if (k[i].glyph == glyph) {
                value = k[i].adjust;
                more = 0;
            }
            if (k[i].last != 0) {
                more = 0;
            } else {
                i++;
            }
        }
    }
    return value;
}

/* Text width in pixels of a glyph string, with kerning, at the given scale. */
s32 func_00454F98(u8 *text, s32 length, f32 scale)
{
    s32 offset;
    s32 glyph = 0;
    s32 next = 0;
    s32 running = 1;
    f32 kern = 0.0f;
    f32 x;
    f32 base;
    f32 quarter = scale * 0.25f;
    s32 left;

    if (D_0021ED58) {
        scale = (f32)(s32)(scale * 10.0f + 0.5f) / 10.0f;
    }
    x = kern;
    func_00454258(text, 0, &glyph);
    left = D_0021DF14[glyph].first >> 25;
    base = (f32)-left * quarter;
    for (offset = 0; running && offset != length; offset++) {
        Glyph *g;
        f32 width;
        f32 offs;
        f32 height;
        f32 pos;
        f32 advance;

        if (text[offset] == 0) {
            running = 0;
            continue;
        }
        offset += func_00454258(text, offset, &glyph);
        g = &D_0021DF14[glyph];
        width = (f32)((g->metrics >> 23) & 0x3F) * scale;
        offs = (f32)(((s32)(g->first >> 25) + 2) & 0xFC) * quarter;
        height = (f32)(((g->metrics >> 29) + 2) & 0xFC);
        x += width - offs;
        advance = (kern + height) * quarter;
        if (offset == length - 1) {
            continue;
        }
        func_00454258(text, offset + 1, &next);
        if (next < 0x10) {
            continue;
        }
        if (g->first & 0xFFF0) {
            pos = x + advance;
            kern = func_00454F98_kern(&D_0021DF18[(g->first >> 4) & 0xFFF], next);
        } else {
            pos = x + advance;
            kern = 0.0f;
        }
        x = pos;
    }
    return (s32)(x - base);
}
