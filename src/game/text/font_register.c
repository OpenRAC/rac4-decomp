/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/frontbin/38DBD8.c (func_0038DE18). */
typedef struct { u32 f0; u32 f4; } FontGlyph;
typedef struct { s32 n; FontGlyph e[1]; } FontData;
extern s32 font_texture_banks[2];
extern FontGlyph *font_glyph_tables[2];
extern u8 *font_kerning_tables[2];
/* Registers a font: stores its texture value and glyph table, and clears bits 4 to 15 of each
   glyph word whose extra record is flagged. */
void font_register(s32 font_index, s32 texture, FontData *font_data) {
    s32 glyph_count = font_data->n;
    s32 j;
    font_texture_banks[font_index] = texture;
    font_glyph_tables[font_index] = font_data->e;
    font_kerning_tables[font_index] = (u8 *)font_data + glyph_count * 8 + 4;
    for (j = 0; j < glyph_count; j++) {
        FontGlyph *e = &font_glyph_tables[font_index][j];
        u8 *q = font_kerning_tables[font_index] + ((e->f0 >> 2) & 0x3FFC);
        if (q != 0 && q[3] != 0) {
            e->f0 &= 0xFFFF000F;
        }
    }
}
