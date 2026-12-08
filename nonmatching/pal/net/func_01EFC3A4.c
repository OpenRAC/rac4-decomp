/* cflags: @ee296 -O2 -G0 -mno-split-addresses -falign-jumps=1 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: BYTES 122/324 (39 words differ).
 *
 * p3.c gives BYTES 122/324 (39 words). The size matches after changing style selection,
 * holding the display methods across the no-metric path, and using the adjacent jump-alignment
 * profile. The first call uses v1 instead of v0 at +0x34/+0x38. The style branch and the
 * scheduled comparisons, floating constants and argument moves differ in both geometry paths.
 * The final callback appears to carry four integer and six floating arguments. Verify the
 * actual installed +0x7C/+0x14/+0x0C providers and the +0xD6A8 metric literal's canonical
 * owner before assuming ABI compatibility. Further flags and explicit temporaries did not
 * resolve the scheduling differences.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EFC3A4 nonmatching/pal/net/func_01EFC3A4.c --diff
 */
#include "common.h"

typedef struct TextBox TextBox;
typedef struct Display Display;

typedef struct {
    u8 pad00[0xC];
    void (*draw)(Display *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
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

extern char D_0019D628[];

/* Draw the enabled cursor or selection geometry. */
void func_01EFC3A4(TextBox *box, Display *display, s32 enabled)
{
    if (enabled != 0) {
        f32 x = box->f18 + box->methods->measure(box, box->f2DC, box->f2C0);
        s32 style;
        f32 y, end, extra;
        f32 base = box->f1C;
        f32 height = box->f28;

        DisplayMethods *methods = display->methods;

        if (box->f8 == 0)
            style = box->f4FC;
        else
            style = box->f508;

        if (box->f2C8 == -1) {
            height -= 2.0f;
            y = base + 4.0f;
            end = base + height;
            x += 6.0f;
            extra = 3.0f;
        } else {
            height -= 4.0f;
            y = base - height * 0.5f;
            end = y + height;
            extra = methods->metric(display, box->f2C4, D_0019D628, 1) * 0.75f;
            methods = display->methods;
        }
        methods->draw(display, box->f4, style, 0, x, y, x, end, box->f18, extra);
    }
}
