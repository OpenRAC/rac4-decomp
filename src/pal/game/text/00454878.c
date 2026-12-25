/* cflags: -G16 */
#include "pal/font.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

s32 D_0021ED5C = 0;
s32 D_0021ED60 = 0;
s32 *D_0021ED64 = 0;
s32 *D_0021ED68 = 0;
extern u32 frame_counter;

extern int upload_palette(int a1, int a2);
extern s32 func_00449760(s32, s32, s32, s32);

/* Rebuild the per-slot handle tables when the frame counter changed or a refresh is pending. */
void func_00454878(void) {
    s32 i;
    s32 j;

    if (D_0021ED60 == frame_counter && D_0021ED64 != 0 && D_0021ED68 != 0 && D_0021ED5C == 0) {
        return;
    }
    D_0021ED60 = frame_counter;
    D_0021ED5C = 0;
    for (i = 0; i < 3; i++) {
        if (current_level >= 0 && D_0021EE98 == 0 && i == 2) {
            continue;
        }
        for (j = 0; j < D_0021DF20[i]->count0; j++) {
            FontData *p = D_0021DF20[i];
            D_003D7CC0[i * 16 + j] = upload_palette((s32)p + p->f90[j], p->f30[j]);
        }
        for (j = 0; j < D_0021DF20[i]->count1; j++) {
            FontData *p = D_0021DF20[i];
            D_003D7C00[i * 16 + j] = func_00449760((s32)p + p->fD0[j], p->f50[j].x - 1, p->f50[j].y - 1,
                                             p->f40[j] == 0x14 ? 2 : 0);
        }
    }
    func_00454B68(font_current);
}

/* Select the font, its glyphs and kerning data, and the two handle rows.
 * Leave the current selection unchanged when the third font is disabled. */
void func_00454B68(s32 font)
{
    if (current_level >= 0 && D_0021EE98 == 0 && font == 2) {
        return;
    }
    font_current = font;
    D_0021DF10 = D_0021DF20[font];
    current_font_glyphs = D_0021DF30[font];
    D_0021DF18 = D_0021DF40[font];
    D_0021ED64 = &D_003D7C00[font * 16];
    D_0021ED68 = &D_003D7CC0[font * 16];
}
