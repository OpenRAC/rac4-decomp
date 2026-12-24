/* PAL version of func_004D3EF8: two messages come from the text table instead of fixed strings, and the text
   ids are one higher. */
#include "common.h"

extern s32 func_00465C08(void);
extern char *func_0045E038(s32);
extern s32 func_0011D920(char *, const char *, ...);
extern void func_00455288(u64, char *, s32, f32, f32, f32, f32, s32, s32, u64, f32, f32);
extern char D_0021FC40[];
extern char D_0021FC48[];
extern char D_0031B770[];
extern u8 D_002214E0__pal;
extern u8 D_0021EE98;
extern u8 D_0021EE99;
extern s32 D_001D3FC0[];

/* Draws the text of the open dialog: a title and up to two lines under it, chosen by the dialog's answer. */
void func_004D4E08(void)
{
    char *title = D_0021FC40;
    char *left = 0;
    char *right = 0;
    s32 draw = 1;

    switch (func_00465C08()) {
    case 8:
        left = func_0045E038(0x8E3);
        right = func_0045E038(0x8DF);
        title = func_0045E038(0x1A3);
        break;
    case 14:
        if (D_002214E0__pal != 0) {
            title = func_0045E038(0x196);
            left = func_0045E038(0x11E8);
            break;
        }
    case 15:
        left = func_0045E038(0x8E3);
        right = func_0045E038(0x8DF);
        title = func_0045E038(0x1A0);
        break;
    case 12:
    case 13:
        title = func_0045E038(0x1AF);
        break;
    case 9:
    case 10:
        title = func_0045E038(0x1AD);
        break;
    case 16:
    case 17:
        title = func_0045E038(0x1AE);
        break;
    case 25:
    case 29:
        title = func_0045E038(0x1AB);
        break;
    case 23:
    case 30:
        title = func_0045E038(0x1AC);
        break;
    case 19:
        title = func_0045E038(0x1B0);
        left = func_0045E038(0x2F12);
        break;
    case 20:
        title = func_0045E038(0x1B2);
        left = func_0045E038(0x2F12);
        break;
    case 3:
        title = func_0045E038(0x194);
        break;
    case 21:
        if (D_002214E0__pal != 0) {
            title = func_0045E038(0x196);
            left = func_0045E038(0x11E8);
        } else if (D_0021EE98 != 0) {
            func_0011D920(D_0031B770, D_0021FC48, func_0045E038(0x199), 1, 1, func_0045E038(0x19A));
            title = D_0031B770;
            left = func_0045E038(0x8E2);
            right = func_0045E038(0x8DF);
        } else {
            title = func_0045E038(0x199);
            left = func_0045E038(0x11E8);
        }
        break;
    case 24:
        title = func_0045E038(0x1B2);
        left = func_0045E038(0x2F12);
        break;
    case 22:
        title = func_0045E038(0x1B1);
        left = func_0045E038(0x2F12);
        break;
    case 27:
        left = func_0045E038(0x8E2);
        right = func_0045E038(0x8DF);
        func_0011D920(D_0031B770, D_0021FC48, func_0045E038(0x1A2), 1, 1, func_0045E038(0x11E8));
        title = D_0031B770;
        break;
    case 26:
        left = func_0045E038(0x8E2);
        right = func_0045E038(0x8DF);
        title = func_0045E038(0x1A5);
        break;
    case 4:
    case 5:
    case 6:
        if (D_0021EE98 != 0 && D_002214E0__pal == 0) {
            left = func_0045E038(0x8E2);
            right = func_0045E038(0x8DF);
            title = func_0045E038(0x19C);
        } else if (D_0021EE99 != 0) {
            left = func_0045E038(0x8E2);
            title = func_0045E038(0x19C);
        } else if (D_002214E0__pal != 0) {
            title = func_0045E038(0x196);
            left = func_0045E038(0x11E8);
        } else {
            title = func_0045E038(0x19E);
            left = func_0045E038(0x11E8);
        }
        break;
    case 7:
        title = func_0045E038(0x196);
        left = func_0045E038(0x11E8);
        break;
    default:
        draw = 0;
        break;
    }
    if (draw) {
        if (title != 0) {
            func_00455288(0x80D6CBBE, title, -1, D_001D3FC0[2], D_001D3FC0[3], 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        }
        if (left != 0) {
            func_00455288(0x80D6CBBE, left, -1, D_001D3FC0[2] - 0x64, D_001D3FC0[3] + 0x46, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        }
        if (right != 0) {
            func_00455288(0x80D6CBBE, right, -1, D_001D3FC0[2] + 0x64, D_001D3FC0[3] + 0x46, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        }
    }
}
