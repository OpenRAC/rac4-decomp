#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
extern void *current_font_glyphs;
/* Returns the glyph count stored before the current glyph table, or -1 when there is no font. */
s32 font_glyph_count(void) {
    s32 count;
    void *glyphs;

    glyphs = current_font_glyphs;
    count = -1;
    if (glyphs != NULL) {
        count = (*(s32 *)((u8 *)(glyphs) + -4));
    }
    return count;
}
