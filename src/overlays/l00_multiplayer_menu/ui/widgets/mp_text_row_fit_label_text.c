/* cflags: @divpad */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x50];
    s32 is_clipping;
    f32 clip_width;
    u8 pad58[8];
    char text[200];
    u8 pad128[4];
    s32 font_mode;
} MpTextRow;

extern char *libc_strncpy(char *, const char *, u32);
extern u32 libc_strlen(const char *);
extern void font_select(s32);
extern s32 font_string_width(char *, s32, f32);
extern f32 mp_layout_screen_width;

// Width of a text in screen units.
static inline f32 text_width(char *s, f32 scale) {
    s32 w = font_string_width(s, libc_strlen(s), scale);
    return w * (scale / mp_layout_screen_width);
}

// Copies the label text and shortens it with "..." until it fits the width at +0x54.
void mp_text_row_fit_label_text(MpTextRow *t, const char *text) {
    s32 n;

    libc_strncpy(t->text, text, 200);
    t->text[199] = 0;
    if (t->is_clipping != 0) {
        font_select(t->font_mode == 2);
        n = libc_strlen(t->text);
        if (t->clip_width < text_width(t->text, 1.0f)) {
            do {
                t->text[n - 1] = '.';
                t->text[n] = '.';
                t->text[n + 1] = '.';
                t->text[n + 2] = 0;
                n--;
            } while (t->clip_width < text_width(t->text, 1.0f));
        }
    }
}
