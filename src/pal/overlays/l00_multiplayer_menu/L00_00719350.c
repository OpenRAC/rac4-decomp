/* cflags: @divpad */
#include "common.h"

typedef struct {
    u8 pad0[0x50];
    s32 f50;
    f32 f54;
    u8 pad58[8];
    char text[200];
    u8 pad128[4];
    s32 f12C;
} Type719350;

extern char *func_0011AFC8(char *, const char *, u32);
extern u32 func_0011AB04(const char *);
extern void func_00454B68(s32);
extern s32 func_00454F98(char *, s32, f32);
extern f32 D_002204A4;

// Width of a text in screen units.
static inline f32 text_width(char *s, f32 scale) {
    s32 w = func_00454F98(s, func_0011AB04(s), scale);
    return w * (scale / D_002204A4);
}

// Copies the label text and shortens it with "..." until it fits the width at +0x54.
void func_L00_00719350(Type719350 *t, const char *text) {
    s32 n;

    func_0011AFC8(t->text, text, 200);
    t->text[199] = 0;
    if (t->f50 != 0) {
        func_00454B68(t->f12C == 2);
        n = func_0011AB04(t->text);
        if (t->f54 < text_width(t->text, 1.0f)) {
            do {
                t->text[n - 1] = '.';
                t->text[n] = '.';
                t->text[n + 1] = '.';
                t->text[n + 2] = 0;
                n--;
            } while (t->f54 < text_width(t->text, 1.0f));
        }
    }
}
