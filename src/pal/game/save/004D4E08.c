/* PAL version of func_004D3EF8: two messages come from the text table instead of fixed strings, and the text
   ids are one higher. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern s32 memcard_screen_get_state(void);
extern char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern void func_00455288(u64, char *, s32, f32, f32, f32, f32, s32, s32, u64, f32, f32);
extern char D_0021FC40[];
extern char D_0021FC48[];
extern char D_0031B770[];
extern u8 D_002214E0__pal;
extern u8 D_0021EE98;
extern u8 D_0021EE99;
extern s32 screen_info[];

/* Draws the text of the open dialog: a title and up to two lines under it, chosen by the dialog's answer. */
void func_004D4E08(void)
{
    char *title = D_0021FC40;
    char *left = 0;
    char *right = 0;
    s32 draw = 1;

    switch (memcard_screen_get_state()) {
    case 8:
        left = text_get(0x8E3);
        right = text_get(0x8DF);
        title = text_get(0x1A3);
        break;
    case 14:
        if (D_002214E0__pal != 0) {
            title = text_get(0x196);
            left = text_get(0x11E8);
            break;
        }
    case 15:
        left = text_get(0x8E3);
        right = text_get(0x8DF);
        title = text_get(0x1A0);
        break;
    case 12:
    case 13:
        title = text_get(0x1AF);
        break;
    case 9:
    case 10:
        title = text_get(0x1AD);
        break;
    case 16:
    case 17:
        title = text_get(0x1AE);
        break;
    case 25:
    case 29:
        title = text_get(0x1AB);
        break;
    case 23:
    case 30:
        title = text_get(0x1AC);
        break;
    case 19:
        title = text_get(0x1B0);
        left = text_get(0x2F12);
        break;
    case 20:
        title = text_get(0x1B2);
        left = text_get(0x2F12);
        break;
    case 3:
        title = text_get(0x194);
        break;
    case 21:
        if (D_002214E0__pal != 0) {
            title = text_get(0x196);
            left = text_get(0x11E8);
        } else if (D_0021EE98 != 0) {
            libc_sprintf(D_0031B770, D_0021FC48, text_get(0x199), 1, 1, text_get(0x19A));
            title = D_0031B770;
            left = text_get(0x8E2);
            right = text_get(0x8DF);
        } else {
            title = text_get(0x199);
            left = text_get(0x11E8);
        }
        break;
    case 24:
        title = text_get(0x1B2);
        left = text_get(0x2F12);
        break;
    case 22:
        title = text_get(0x1B1);
        left = text_get(0x2F12);
        break;
    case 27:
        left = text_get(0x8E2);
        right = text_get(0x8DF);
        libc_sprintf(D_0031B770, D_0021FC48, text_get(0x1A2), 1, 1, text_get(0x11E8));
        title = D_0031B770;
        break;
    case 26:
        left = text_get(0x8E2);
        right = text_get(0x8DF);
        title = text_get(0x1A5);
        break;
    case 4:
    case 5:
    case 6:
        if (D_0021EE98 != 0 && D_002214E0__pal == 0) {
            left = text_get(0x8E2);
            right = text_get(0x8DF);
            title = text_get(0x19C);
        } else if (D_0021EE99 != 0) {
            left = text_get(0x8E2);
            title = text_get(0x19C);
        } else if (D_002214E0__pal != 0) {
            title = text_get(0x196);
            left = text_get(0x11E8);
        } else {
            title = text_get(0x19E);
            left = text_get(0x11E8);
        }
        break;
    case 7:
        title = text_get(0x196);
        left = text_get(0x11E8);
        break;
    default:
        draw = 0;
        break;
    }
    if (draw) {
        if (title != 0) {
            func_00455288(0x80D6CBBE, title, -1, screen_info[2], screen_info[3], 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        }
        if (left != 0) {
            func_00455288(0x80D6CBBE, left, -1, screen_info[2] - 0x64, screen_info[3] + 0x46, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        }
        if (right != 0) {
            func_00455288(0x80D6CBBE, right, -1, screen_info[2] + 0x64, screen_info[3] + 0x46, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        }
    }
}
