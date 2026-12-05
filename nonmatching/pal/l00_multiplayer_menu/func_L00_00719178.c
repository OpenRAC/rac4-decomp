/* PAL SCES_532.85. BYTES 167/472 (69 words). Trimming and ellipsis loop code generation differs. Verify the text bounds, including all-space input and widths requiring repeated truncation.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_00719178 nonmatching/pal/l00_multiplayer_menu/func_L00_00719178.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x50];
    s32 fitText;
    f32 width;
    u8 pad58[8];
    char text[200];
    u8 pad128[4];
    s32 font;
} TextWidget;

extern char *func_0011AFC8(char *, const char *, u32);
extern s32 func_0011AB04(const char *);
extern void func_00454B68(s32);
extern s32 func_00454F98(const char *, s32, f32);
extern f32 D_L00_002204A4;

void func_L00_00719178(TextWidget *widget, const char *source) {
    char *text = widget->text;
    if (source == 0) {
        widget->text[0] = 0;
        return;
    }
    func_0011AFC8(text, source, 200);
    widget->text[199] = 0;
    {
        s32 i = func_0011AB04(text);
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
        char *tail;
        f32 measured;
        func_00454B68(widget->font == 2);
        length = func_0011AB04(text);
        measured = (f32)func_00454F98(text, func_0011AB04(text), 1.0f) * (1.0f / D_L00_002204A4);
        if (widget->width < measured) {
            tail = (char *)widget + (length + 0x62);
            do {
            tail[-3] = '.';
            tail[-2] = '.';
            tail[-1] = '.';
            tail[0] = 0;
            tail--;
            measured = (f32)func_00454F98(text, func_0011AB04(text), 1.0f) * (1.0f / D_L00_002204A4);
            } while (widget->width < measured);
        }
    }
}
