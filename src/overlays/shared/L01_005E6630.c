#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    s32 flags;
    u8 pad4[0xE0];
    s32 duration;
    s32 active;
} Entry;

extern Entry D_0032FB98[];
extern f32 D_003ADD50[];
extern s32 D_0021E824, D_0021E828;
extern s32 gui_context_current(void);
extern s32 gui_context_select(s32);
extern s32 func_L00_0061E740(s32);
extern s32 gui_element_set_text_level(s32, u32);
extern s32 func_L00_0069C530(s32, f32 *, f32 *);
extern s32 gui_element_set_x_level(s32, f32);
extern s32 gui_element_set_y_level(s32, f32);
extern s32 func_L00_0069C890(s32, f32, f32);
extern void func_L00_00625838(s32, s32, s32);

/* Set the display duration and fit the indicator to the current viewport. */
void func_L01_005E6630(s32 index, u32 value, s32 duration)
{
    s32 saved, mode;
    f32 x, y;

    if (D_0021E824 != 1) return;
    saved = gui_context_current();
    gui_context_select(index);
    mode = func_L00_0061E740(index);
    if (duration < 0) duration = 300;
    D_0032FB98[index].duration = duration;
    D_0032FB98[index].flags |= 0x10;
    gui_element_set_text_level(0xE000C, 0);
    gui_element_set_text_level(0xE000C, value);
    x = 0.0f;
    y = 0.0f;
    func_L00_0069C530(0xE000C, &x, &y);
    if (D_0021E824 == 0 && D_0021E828 == 1) {
        gui_element_set_y_level(0xE000C, 0.5f);
    } else if (D_0021E824 == 1) {
        f32 left = 0.5f;
        f32 top = 0.5f;

        switch (mode) {
        case 2:
            top = 0.95f - y * 0.5f;
            break;
        case 3:
            top = 0.45f - y * 0.5f;
            break;
        case 4:
            left = 0.25f;
            top = 0.45f - y * 0.5f;
            break;
        }
        gui_element_set_x_level(0xE000C, left);
        gui_element_set_y_level(0xE000C, top);
    } else {
        gui_element_set_y_level(0xE000C, 0.95f - y * 0.5f);
    }
    func_L00_0069C890(0xE000C, D_003ADD50[mode], y);
    if (D_0032FB98[index].active) {
        func_L00_00625838(index, 0, 0xE000C);
    }
    gui_context_select(saved);
}
