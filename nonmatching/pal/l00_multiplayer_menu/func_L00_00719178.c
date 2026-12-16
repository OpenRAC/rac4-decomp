/* cflags: @divpad */
/* PAL SCES_532.85 near miss. BYTES 0/472 after relocation masking. Interface or input assumptions under review.
 * Check trimming on all-space strings and the minimum width for an ellipsis. Both loops assume usable text remains.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_00719178 nonmatching/pal/l00_multiplayer_menu/func_L00_00719178.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x50];
    s32 fitText;
    f32 width;
    u8 pad58[8];
    u8 text[204];
    s32 font;
} TextWidget;

extern u8 *func_0011AFC8(u8 *, const u8 *, u32);
extern s32 func_0011AB04(const u8 *);
extern void func_00454B68(s32);
extern s32 func_00454F98(const u8 *, s32, f32);
extern f32 D_L00_002204A4;

void func_L00_00719178(TextWidget *widget, const u8 *source) {
    u8 *text;
    if (source == 0) {
        widget->text[0] = 0;
        return;
    }
    func_0011AFC8(widget->text, source, 200);
    widget->text[199] = 0;
    {
        s32 i = func_0011AB04(widget->text);

        if (i != 0) {
            i--;
            while (widget->text[i] == ' ' && !(widget->text[(i > 0) * (i - 1)] & 0x80)) {
                i--;
            }
            widget->text[i + 1] = 0;
        }
    }
    if (widget->fitText) {
        s32 length;
        u8 *tail;
        f32 measured;
        func_00454B68(widget->font == 2);
        text = widget->text;
        length = func_0011AB04(text);
        measured = (f32)func_00454F98(text, func_0011AB04(text), 1.0f) * (1.0f / D_L00_002204A4);
        if (widget->width < measured) {
            tail = (u8 *)(length + (u32)text);
            do {
                tail[-1] = '.';
                tail[0] = '.';
                tail[1] = '.';
                tail[2] = 0;
                tail--;
                measured = (f32)func_00454F98(text, func_0011AB04(text), 1.0f) * (1.0f / D_L00_002204A4);
            } while (widget->width < measured);
        }
    }
}
