/* cflags: -G16 */
#include "common.h"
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

extern s32 D_0021DE10;
extern u8 D_0021EE18;
extern FontData *D_0021DE88;
extern FontGlyph *D_0021DE8C;
extern FontKern *D_0021DE90;
extern FontData *D_0021DE98[3];
extern FontGlyph *D_0021DEA8[3];
extern FontKern *D_0021DEB8[3];
extern s32 D_0021DEC4;
extern s32 *D_0021ECE4;
extern s32 *D_0021ECE8;
extern s32 D_003D7C80[];
extern s32 D_003D7BC0[];

void func_00454350(s32 font);
s32 func_00454C38(f32 *width, f32 *height, s32 mode);
s32 func_00454E18(const u8 *text, s32 length, f32 scale);
s32 func_00454F98(const u8 *text, s32 length, f32 scale);

s32 *D_0021ECE4 = 0;
s32 *D_0021ECE8 = 0;
extern u32 D_002212CC;

extern int func_00449298(int a1, int a2);
extern s32 func_004230F8(s32, s32, s32, s32);

/* Select the font, its glyphs and kerning data, and the two handle rows.
 * Leave the current selection unchanged when the third font is disabled. */
void func_00454350(s32 font)
{
    if (D_0021DE10 >= 0 && D_0021EE18 == 0 && font == 2) {
        return;
    }
    D_0021DEC4 = font;
    D_0021DE88 = D_0021DE98[font];
    D_0021DE8C = D_0021DEA8[font];
    D_0021DE90 = D_0021DEB8[font];
    D_0021ECE4 = &D_003D7BC0[font * 16];
    D_0021ECE8 = &D_003D7C80[font * 16];
}
