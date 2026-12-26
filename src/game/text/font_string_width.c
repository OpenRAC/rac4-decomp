#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u32 first;
    u32 metrics;
} Glyph;

typedef struct {
    s16 glyph;
    s8 adjust;
    u8 last;
} Kern;

extern Glyph *current_font_glyphs;
extern Kern *current_font_kerning;
u8 font_round_scale = 0;
extern s32 font_decode_char(const u8 *arg0, s32 arg1, s32 *arg2);

/* Adjustment of the kerning list k for the following glyph, 0 when it has none. */
static inline s32 kerningAdjustment(Kern *k, s32 glyph)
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
s32 font_string_width(const u8 *text, s32 length, f32 scale)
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

    if (font_round_scale) {
        scale = (f32)(s32)(scale * 10.0f + 0.5f) / 10.0f;
    }
    x = kern;
    font_decode_char(text, 0, &glyph);
    left = current_font_glyphs[glyph].first >> 25;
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
        offset += font_decode_char(text, offset, &glyph);
        g = &current_font_glyphs[glyph];
        width = (f32)((g->metrics >> 23) & 0x3F) * scale;
        offs = (f32)(((s32)(g->first >> 25) + 2) & 0xFC) * quarter;
        height = (f32)(((g->metrics >> 29) + 2) & 0xFC);
        x += width - offs;
        advance = (kern + height) * quarter;
        if (offset == length - 1) {
            continue;
        }
        font_decode_char(text, offset + 1, &next);
        if (next < 0x10) {
            continue;
        }
        if (g->first & 0xFFF0) {
            pos = x + advance;
            kern = kerningAdjustment((Kern *)((u32)current_font_kerning + ((g->first >> 2) & 0x3FFC)), next);
        } else {
            pos = x + advance;
            kern = 0.0f;
        }
        x = pos;
    }
    return (s32)(x - base);
}
