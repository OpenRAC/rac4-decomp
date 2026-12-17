/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct TextBox TextBox;
typedef struct Display Display;

typedef struct {
    u8 pad00[0xC];
    void (*draw)(Display *, s32, f32, f32, f32, f32, f32, f32, s32, s32);
    u8 pad10[4];
    f32 (*metric)(Display *, s32, char *, s32);
} DisplayMethods;

struct Display {
    DisplayMethods *methods;
};

typedef struct {
    u8 pad00[0x7C];
    f32 (*measure)(TextBox *, s32, s32);
} TextBoxMethods;

struct TextBox {
    u8 pad00[4];
    s32 f4;
    s32 f8;
    u8 pad0C[0xC];
    f32 f18;
    f32 f1C;
    u8 pad20[8];
    f32 f28;
    u8 pad2C[0x84];
    TextBoxMethods *methods;
    u8 padB4[0x20C];
    s32 f2C0;
    s32 f2C4;
    s32 f2C8;
    u8 pad2CC[0x10];
    s32 f2DC;
    u8 pad2E0[0x21C];
    s32 f4FC;
    u8 pad500[8];
    s32 f508;
};

extern char D_0019D6A8[];

void func_01EFC3A4__pal(TextBox *box, Display *display, s32 enabled) {
    if (enabled != 0) {
        f32 x = box->f18 + box->methods->measure(box, box->f2DC, box->f2C0);
        s32 style;
        f32 y, end, extra;
        f32 base, height;
        DisplayMethods *methods;
        s32 mode = box->f2C8;
        if (box->f8)
            style = box->f508;
        else
            style = box->f4FC;
        base = box->f1C;
        height = box->f28;

        methods = display->methods;
        if (mode == -1) {
            height -= 2.0f;
            y = base + 4.0f;
            end = base + height;
            x += 6.0f;
            extra = 3.0f;
        } else {
            height -= 4.0f;
            y = base - height * 0.5f;
            end = y + height;
            extra = methods->metric(display, box->f2C4, D_0019D6A8, 1) * 0.75f;
        }
        display->methods->draw(display, box->f4, x, y, x, end, box->f18, extra, style, 0);
    }
}
