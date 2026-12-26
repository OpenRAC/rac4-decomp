/* cflags: -G16 */
#include "pal/font.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

s32 font_textures_reload_pending = 0;
s32 font_texture_refresh_frame = 0;
s32 *D_0021ED64 = 0;
s32 *D_0021ED68 = 0;
extern u32 frame_counter;

extern int upload_palette(int a1, int a2);
extern s32 texture_upload_queue_image(s32, s32, s32, s32);

/* Rebuild the per-slot handle tables when the frame counter changed or a refresh is pending. */
void font_upload_textures(void) {
    s32 i;
    s32 j;

    if (font_texture_refresh_frame == frame_counter && D_0021ED64 != 0 && D_0021ED68 != 0 && font_textures_reload_pending == 0) {
        return;
    }
    font_texture_refresh_frame = frame_counter;
    font_textures_reload_pending = 0;
    for (i = 0; i < 3; i++) {
        if (current_level >= 0 && D_0021EE98 == 0 && i == 2) {
            continue;
        }
        for (j = 0; j < font_texture_banks[i]->count0; j++) {
            FontData *p = font_texture_banks[i];
            font_palette_ids[i * 16 + j] = upload_palette((s32)p + p->f90[j], p->f30[j]);
        }
        for (j = 0; j < font_texture_banks[i]->count1; j++) {
            FontData *p = font_texture_banks[i];
            font_glyph_texture_ids[i * 16 + j] = texture_upload_queue_image((s32)p + p->fD0[j], p->f50[j].x - 1, p->f50[j].y - 1,
                                             p->f40[j] == 0x14 ? 2 : 0);
        }
    }
    font_select(font_current);
}

/* Select the font, its glyphs and kerning data, and the two handle rows.
 * Leave the current selection unchanged when the third font is disabled. */
void font_select(s32 font)
{
    if (current_level >= 0 && D_0021EE98 == 0 && font == 2) {
        return;
    }
    font_current = font;
    current_font_textures = font_texture_banks[font];
    current_font_glyphs = font_glyph_tables[font];
    current_font_kerning = font_kerning_tables[font];
    D_0021ED64 = &font_glyph_texture_ids[font * 16];
    D_0021ED68 = &font_palette_ids[font * 16];
}
