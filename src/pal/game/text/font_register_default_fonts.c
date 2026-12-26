/* cflags: -G16 */
#include "pal/font.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u32 f0;
    u32 f4;
} TableEntry;

typedef struct {
    s32 count;
    TableEntry entries[1];
} EntryTable;

extern u8 default_font_first_texture[], default_font_second_texture[], D_003E5980[];
extern EntryTable default_font_first_glyphs[], default_font_second_glyphs[], D_003F0680[];
extern void font_register(s32, u8 *, EntryTable *);

/* Initialize the two common tables and use the third slot only when enabled. */
void font_register_default_fonts(void)
{
    font_register(0, default_font_first_texture, default_font_first_glyphs);
    font_register(1, default_font_second_texture, default_font_second_glyphs);
    if (current_level < 0 || D_0021EE98 != 0) {
        font_register(2, D_003E5980, D_003F0680);
    } else {
        font_texture_banks[2] = NULL;
        font_glyph_tables[2] = NULL;
        font_kerning_tables[2] = NULL;
    }
    font_select(0);
}
