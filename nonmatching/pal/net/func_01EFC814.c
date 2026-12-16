/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-mips4 */
/* PAL SCES_532.85 near miss. BYTES 0/384 after relocation masking. Interface or input assumptions under review.
 * The extra floating argument to func_01EFC7B4 still conflicts with its existing prototype.
 * Reproduce with python3 tools/check_func.py --version pal func_01EFC814 nonmatching/pal/net/func_01EFC814.c --diff
 */
#include "common.h"

typedef struct TextBox TextBox;
typedef struct {
    u8 pad00[0x7C];
    f32 (*measure)(TextBox *, s32, s32);
} TextBoxMethods;

struct TextBox {
    u8 pad00[0xB0];
    TextBoxMethods *methods;
    u8 padB4[4];
    s8 text[0x200];
    u8 pad2B8[8];
    s32 f2C0;
    u8 pad2C4[0x18];
    s32 f2DC;
    s32 f2E0;
    u8 pad2E4[0x200];
    f32 f4E4;
};

extern s32 func_01EFCDF0(s8 *, s32);
extern void func_01EFC7B4(s32, s32, s32, f32, u8 *);
extern s32 D_0016E638;
extern char D_0019D6B0[], D_0019D700[], D_0019D750[];

void func_01EFC814(TextBox *box) {
    s32 position = box->f2C0;
    f32 width;

    if (position != box->f2DC || position <= 0)
        return;

    if (D_0016E638 != 0) {
        do {
            box->f2DC = func_01EFCDF0(box->text, box->f2DC);
            width = box->methods->measure(box, box->f2DC, box->f2C0);
            func_01EFC7B4((s32)D_0019D6B0, box->f2DC, box->f2C0, width, (u8 *)box->text);
        } while (width < box->f4E4 && box->f2DC > 0);
        do {
            box->f2E0 = func_01EFCDF0(box->text, box->f2E0);
            width = box->methods->measure(box, box->f2DC, box->f2E0);
            func_01EFC7B4((s32)D_0019D700, box->f2DC, box->f2E0, width, (u8 *)box->text);
        } while (box->f4E4 < width);
    } else {
        box->f2DC = func_01EFCDF0(box->text, position);
        do {
            box->f2E0 = func_01EFCDF0(box->text, box->f2E0);
            width = box->methods->measure(box, box->f2DC, box->f2E0);
            func_01EFC7B4((s32)D_0019D750, box->f2DC, box->f2E0, width, (u8 *)box->text);
        } while (box->f4E4 < width);
    }
}
