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
extern FontGlyph *D_0021DF14;
extern FontKern *D_0021DF18;
extern FontData *D_0021DE98[3];
extern FontGlyph *font_glyph_tables[3];
extern FontKern *D_0021DEB8[3];
extern s32 D_0021DF4C;
extern s32 *D_0021ED64;
extern s32 *D_0021ED68;
extern s32 D_003D7CC0[];
extern s32 D_003D7C00[];

void func_00454878(void);
void func_00454298(void);
void func_00454350(s32 font);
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

extern u8 D_001743C0[], D_0017CF80[], D_003E5940[];
extern EntryTable D_00173C00[], D_0017C740[], D_003F0640[];
extern void font_register(s32, u8 *, EntryTable *);

/* Initialize the two common tables and use the third slot only when enabled. */
void func_00454298(void)
{
    font_register(0, D_001743C0, D_00173C00);
    font_register(1, D_0017CF80, D_0017C740);
    if (current_level < 0 || D_0021EE18 != 0) {
        font_register(2, D_003E5940, D_003F0640);
    } else {
        D_0021DE98[2] = NULL;
        font_glyph_tables[2] = NULL;
        D_0021DEB8[2] = NULL;
    }
    func_00454350(0);
}
