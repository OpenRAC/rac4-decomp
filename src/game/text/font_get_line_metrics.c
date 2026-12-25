#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u32 first;
    u32 metrics;
} Glyph;
extern Glyph *current_font_glyphs;
extern s32 font_glyph_count(void);
/* Writes the line width and height of the current font, from glyph 0x41 when use_reference is
   set, else from the widest glyph. Returns 0 when there is no font or no glyphs. */
s32 font_get_line_metrics(f32 *width, f32 *height, s32 use_reference)
{
    s32 result;
    *width = 0.0f;
    *height = 0.0f;
    result = 0;
    if (current_font_glyphs != 0) {
        if (use_reference != 0) {
            *width = (f32)((current_font_glyphs[0x41].metrics >> 17) & 0x3F);
            *height = (f32)((current_font_glyphs[0x41].metrics >> 9) & 0xFF) * 0.25f;
            result = 1;
        } else {
            s32 count = font_glyph_count();
            if (count > 0) {
                s32 i;
                u32 maximum = 0;
                for (i = 0; i < count; i++) {
                    u32 current = (current_font_glyphs[i].metrics >> 17) & 0x3F;
                    if (maximum < current) {
                        maximum = current;
                        *height = (f32)((current_font_glyphs[i].metrics >> 9) & 0xFF) * 0.25f;
                    }
                }
                *width = (f32)maximum;
                result = 1;
            }
        }
    }
    return result;
}
