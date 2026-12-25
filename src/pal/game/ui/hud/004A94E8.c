#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Counter {
    u8 pad0[0x5C];
    char text[0x6];
    char digits[0x16];
    s32 x78;
    u8 pad7C[0x14];
    f32 offset;
    s32 length;
    u8 pad98[0x20];
} Counter;

extern Counter D_00308208[];
extern s32 D_00221750;
extern char D_0021F770[];
extern char D_0021F778[];
extern f32 ui_text_scale_x;
extern f32 ui_screen_width;
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 libc_strlen(char *);
extern void func_004A9718(s32, s32);
extern void func_00454B68(s32);
extern s32 func_004A2798(s32 *, s32);
extern void gui_element_get_size(s32, f32 *, f32 *);
extern s32 font_string_width_scaled(char *, s32, f32);
extern s32 gui_element_get_position(s32, f32 *, f32 *);
extern void func_005052D0(s32, f32, f32);

// Writes a number into counter i and, when its length changed, measures
// the text and moves the two widgets that follow it.
void func_004A94E8(s32 i, s32 n)
{
    Counter *c = &D_00308208[i];
    s32 old = c->length;
    f32 x;
    f32 y;
    f32 z;
    f32 w;

    if (n == 0) {
        libc_sprintf(c->digits, D_0021F770);
        libc_sprintf(c->text, D_0021F770);
        c->length = 0;
    } else {
        libc_sprintf(c->digits, D_0021F778, n);
        c->length = libc_strlen(c->digits);
    }
    if (c->length != old) {
        func_004A9718(i, 0);
        c->x78 = 0;
        func_00454B68(0);
        gui_element_get_size(func_004A2798(&D_00221750, 0x30), &x, &y);
        /* Retail tests the address of c->text as well, so the original
           probably called a helper that takes a string pointer. */
        if (c->text && x != 0.0f) {
            w = font_string_width_scaled(c->text, -1, x * ui_text_scale_x) / ui_screen_width;
        } else {
            w = 0.0f;
        }
        c->offset = w;
        if (1.0f < w) {
            c->offset = w * 0.001953125f;
        }
        gui_element_get_position(func_004A2798(&D_00221750, 0x30), &x, &z);
        gui_element_get_position(func_004A2798(&D_00221750, 0x31), &z, &y);
        func_005052D0(func_004A2798(&D_00221750, 0x31), x + c->offset, y);
        gui_element_get_position(func_004A2798(&D_00221750, 0x32), &z, &y);
        func_005052D0(func_004A2798(&D_00221750, 0x32), x + c->offset + 0.025f, y);
    }
}
