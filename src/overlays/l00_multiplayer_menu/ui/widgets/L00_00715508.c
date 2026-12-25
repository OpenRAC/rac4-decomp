/* cflags: @divpad */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x50];
    s32 f50;
    f32 f54;
    u8 pad58[8];
    char text[200];
    u8 pad128[4];
    s32 f12C;
} Type719350;

extern char *libc_strncpy(char *, const char *, u32);
extern u32 libc_strlen(const char *);
extern void func_00454350(s32);
extern s32 func_00454780(char *, s32, f32);
extern f32 D_002203EC;

// Width of a text in screen units.
static inline f32 text_width(char *s, f32 scale) {
    s32 w = func_00454780(s, libc_strlen(s), scale);
    return w * (scale / D_002203EC);
}

// Copies the label text and shortens it with "..." until it fits the width at +0x54.
void func_L00_00715508(Type719350 *t, const char *text) {
    s32 n;

    libc_strncpy(t->text, text, 200);
    t->text[199] = 0;
    if (t->f50 != 0) {
        func_00454350(t->f12C == 2);
        n = libc_strlen(t->text);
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
