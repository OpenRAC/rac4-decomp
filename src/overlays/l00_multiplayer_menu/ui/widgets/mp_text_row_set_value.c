/* cflags: @divpad */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"


typedef struct {
    u8 pad0[0x50];
    s32 fitText;
    f32 width;
    u8 pad58[8];
    u8 text[204];
    s32 font;
} TextWidget;

extern u8 *libc_strncpy(u8 *, const u8 *, u32);
extern s32 libc_strlen(const u8 *);
extern void font_select(s32);
extern s32 font_string_width(const u8 *, s32, f32);
extern f32 mp_layout_screen_width;

/* Stores the value text, trims trailing spaces and, when fitting is on, cuts it with '...' until
   it fits the width; null clears it. */
void mp_text_row_set_value(TextWidget *row, const u8 *value) {
    u8 *text;
    if (value == 0) {
        row->text[0] = 0;
        return;
    }
    libc_strncpy(row->text, value, 200);
    row->text[199] = 0;
    {
        s32 i = libc_strlen(row->text);

        if (i != 0) {
            i--;
            while (row->text[i] == ' ' && !(row->text[(i > 0) * (i - 1)] & 0x80)) {
                i--;
            }
            row->text[i + 1] = 0;
        }
    }
    if (row->fitText) {
        s32 length;
        u8 *tail;
        f32 measured;
        font_select(row->font == 2);
        text = row->text;
        length = libc_strlen(text);
        measured = (f32)font_string_width(text, libc_strlen(text), 1.0f) * (1.0f / mp_layout_screen_width);
        if (row->width < measured) {
            tail = (u8 *)(length + (u32)text);
            do {
                tail[-1] = '.';
                tail[0] = '.';
                tail[1] = '.';
                tail[2] = 0;
                tail--;
                measured = (f32)font_string_width(text, libc_strlen(text), 1.0f) * (1.0f / mp_layout_screen_width);
            } while (row->width < measured);
        }
    }
}
