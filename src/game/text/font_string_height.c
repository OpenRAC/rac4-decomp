/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u32 first;
    u32 metrics;
} Glyph;
extern Glyph *current_font_glyphs[];
extern s32 font_decode_char(const u8 *, s32, s32 *);
/* Returns the height in pixels of the tallest glyph among the first length characters of a
   string at the given scale, counting a quarter of one glyph metric on top. */
s32 font_string_height(const u8 *text, s32 length, f32 scale)
{
    s32 offset = 0;
    s32 running = 1;
    f32 maximum = 0.0f;
    s32 glyph = 0;
    for (; running && offset != length; offset++) {
        if (text[offset] == 0) {
            running = 0;
        } else {
            f32 width, height, value;
            offset += font_decode_char(text, offset, &glyph);
            width = (f32)((current_font_glyphs[0][glyph].metrics >> 17) & 0x3F) * scale;
            height = (f32)((current_font_glyphs[0][glyph].metrics >> 9) & 0xFF) * scale;
            value = width + height * 0.25f;
            if (maximum < value)
                maximum = value;
        }
    }
    return (s32)maximum;
}
