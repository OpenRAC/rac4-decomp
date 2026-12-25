/* cflags: -mno-split-addresses */
/* Reference: OpenRAC/rac3-decomp@cd0e7c20fd8a93116566ba2e024fa2f3536bd30c
 * src/frontbin/38DED0.c func_0038E3C8.
 * Independently reconstructed from RAC4 PAL retail. */
#include "pal/font.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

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
            width = (f32)((current_font_glyphs[glyph].metrics >> 17) & 0x3F) * scale;
            height = (f32)((current_font_glyphs[glyph].metrics >> 9) & 0xFF) * scale;
            value = width + height * 0.25f;
            if (maximum < value)
                maximum = value;
        }
    }
    return (s32)maximum;
}
