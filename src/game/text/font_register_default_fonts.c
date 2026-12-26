/* cflags: -G16 */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct {
    s16 x;
    s16 y;
} FontSize16;

typedef struct {
    u8 count0;
    u8 count1;
    u8 pad02[0x2E];
    u8 f30[0x10];
    u8 f40[0x10];
    FontSize16 f50[0x10];
    s32 f90[0x10];
    s32 fD0[0x10];
} FontData;

typedef struct {
    u32 first;
    u32 metrics;
} FontGlyph;

typedef struct {
    s16 glyph;
    s8 adjust;
    u8 last;
} FontKern;

extern s32 current_level;
extern u8 D_0021EE18;
extern FontData *D_0021DF10;
extern FontGlyph *screen_blur_source_address;
extern FontKern *screen_blur_history_buffer;
extern FontData *font_texture_banks[3];
extern FontGlyph *font_glyph_tables[3];
extern FontKern *font_kerning_tables[3];
extern s32 disc_read_bank_is_done_method;
extern s32 *D_0021ED64;
extern s32 *D_0021ED68;
extern s32 D_003D7CC0[];
extern s32 D_003D7C00[];

void func_00454878(void);
void font_register_default_fonts(void);
void font_select(s32 font);
s32 func_00454C38(f32 *width, f32 *height, s32 mode);
s32 func_00454E18(const u8 *text, s32 length, f32 scale);
s32 func_00454F98(const u8 *text, s32 length, f32 scale);

typedef struct {
    u32 f0;
    u32 f4;
} TableEntry;

typedef struct {
    s32 count;
    TableEntry entries[1];
} EntryTable;

extern u8 default_font_first_texture[], default_font_second_texture[], D_003E5940[];
extern EntryTable default_font_first_glyphs[], default_font_second_glyphs[], D_003F0640[];
extern void font_register(s32, u8 *, EntryTable *);

/* Initialize the two common tables and use the third slot only when enabled. */
void font_register_default_fonts(void)
{
    font_register(0, default_font_first_texture, default_font_first_glyphs);
    font_register(1, default_font_second_texture, default_font_second_glyphs);
    if (current_level < 0 || D_0021EE18 != 0) {
        font_register(2, D_003E5940, D_003F0640);
    } else {
        font_texture_banks[2] = NULL;
        font_glyph_tables[2] = NULL;
        font_kerning_tables[2] = NULL;
    }
    font_select(0);
}
