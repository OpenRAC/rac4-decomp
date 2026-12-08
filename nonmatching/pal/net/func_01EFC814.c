/* cflags: @ee296 -O2 -G0 -mno-split-addresses -falign-jumps=1 -falign-loops=1 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: SIZE ours 380 / disc 384.
 *
 * p7.c gives SIZE ours 380 / disc 384. This is the best draft with the tracked four-argument
 * func_01EFC7B4 declaration. The PAL caller also sets f12 to the measured width, but the PAL
 * callee uses only a1, a2 and a3; the historical float parameter needs independent contract
 * evidence. The closer stack and initial guards are preserved; the callback setup and loop
 * back-edge delay slots still differ. The +0x7C measure callback and text bounds need
 * verification. The width loops rely on the measured terminal span fitting, and the proposed
 * literal/flag names need independent canonical binding evidence. The eight-run log records
 * two Windows scratch-script collisions, for which neither object was accepted.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EFC814 nonmatching/pal/net/func_01EFC814.c --diff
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
extern void func_01EFC7B4(s32, s32, s32, u8 *);
extern s32 D_0016E5B8;
extern char D_0019D630[], D_0019D680[], D_0019D6D0[];

/* Trim the visible text span until the measured width fits. */
void func_01EFC814(TextBox *box)
{
    s32 position = box->f2C0;
    f32 width;
    s8 *text = box->text;

    if (position != box->f2DC || position <= 0)
        return;

    if (D_0016E5B8 != 0) {
        do {
            box->f2DC = func_01EFCDF0(text, box->f2DC);
            width = box->methods->measure(box, box->f2DC, box->f2C0);
            func_01EFC7B4((s32)D_0019D630, box->f2DC, box->f2C0, (u8 *)text);
        } while (width < box->f4E4 && box->f2DC > 0);
        do {
            box->f2E0 = func_01EFCDF0(text, box->f2E0);
            width = box->methods->measure(box, box->f2DC, box->f2E0);
            func_01EFC7B4((s32)D_0019D680, box->f2DC, box->f2E0, (u8 *)text);
        } while (box->f4E4 < width);
    } else {
        box->f2DC = func_01EFCDF0(text, position);
        do {
            box->f2E0 = func_01EFCDF0(text, box->f2E0);
            width = box->methods->measure(box, box->f2DC, box->f2E0);
            func_01EFC7B4((s32)D_0019D6D0, box->f2DC, box->f2E0, (u8 *)text);
        } while (box->f4E4 < width);
    }
}
