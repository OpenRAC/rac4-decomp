/* cflags: -G16 */
#include "pal/font.h"

s32 D_0021ED5C = 0;
s32 D_0021ED60 = 0;
s32 *D_0021ED64 = 0;
s32 *D_0021ED68 = 0;
extern u32 D_002212CC;

extern int func_00449298(int a1, int a2);
extern s32 func_00449760(s32, s32, s32, s32);

/* Rebuild the per-slot handle tables when the frame counter changed or a refresh is pending. */
void func_00454878(void) {
    s32 i;
    s32 j;

    if (D_0021ED60 == D_002212CC && D_0021ED64 != 0 && D_0021ED68 != 0 && D_0021ED5C == 0) {
        return;
    }
    D_0021ED60 = D_002212CC;
    D_0021ED5C = 0;
    for (i = 0; i < 3; i++) {
        if (D_0021DE98 >= 0 && D_0021EE98 == 0 && i == 2) {
            continue;
        }
        for (j = 0; j < D_0021DF20[i]->count0; j++) {
            FontData *p = D_0021DF20[i];
            D_003D7CC0[i * 16 + j] = func_00449298((s32)p + p->f90[j], p->f30[j]);
        }
        for (j = 0; j < D_0021DF20[i]->count1; j++) {
            FontData *p = D_0021DF20[i];
            D_003D7C00[i * 16 + j] = func_00449760((s32)p + p->fD0[j], p->f50[j].x - 1, p->f50[j].y - 1,
                                             p->f40[j] == 0x14 ? 2 : 0);
        }
    }
    func_00454B68(D_0021DF4C);
}

/* Select the font, its glyphs and kerning data, and the two handle rows.
 * Leave the current selection unchanged when the third font is disabled. */
void func_00454B68(s32 font)
{
    if (D_0021DE98 >= 0 && D_0021EE98 == 0 && font == 2) {
        return;
    }
    D_0021DF4C = font;
    D_0021DF10 = D_0021DF20[font];
    D_0021DF14 = D_0021DF30[font];
    D_0021DF18 = D_0021DF40[font];
    D_0021ED64 = &D_003D7C00[font * 16];
    D_0021ED68 = &D_003D7CC0[font * 16];
}
