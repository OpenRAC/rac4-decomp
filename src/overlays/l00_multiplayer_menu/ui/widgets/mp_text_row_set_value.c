/* cflags: @divpad */
#include "common.h"
#include "names/core.h"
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
extern void func_00454350(s32);
extern s32 func_00454780(const u8 *, s32, f32);
extern f32 D_002203EC;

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
        func_00454350(row->font == 2);
        text = row->text;
        length = libc_strlen(text);
        measured = (f32)func_00454780(text, libc_strlen(text), 1.0f) * (1.0f / D_002203EC);
        if (row->width < measured) {
            tail = (u8 *)(length + (u32)text);
            do {
                tail[-1] = '.';
                tail[0] = '.';
                tail[1] = '.';
                tail[2] = 0;
                tail--;
                measured = (f32)func_00454780(text, libc_strlen(text), 1.0f) * (1.0f / D_002203EC);
            } while (row->width < measured);
        }
    }
}
