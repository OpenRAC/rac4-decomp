#include "common.h"
#include "names/pal/levels.h"

extern void gui_element_set_flags_level(void *, s32, s32);
extern void func_L00_006A0AF8(void *, void *);
extern s32 func_L00_006A0BE8(s32, s32);
extern s32 ui_color_pulse_mp(s32, s32, s32, s32, s32, s32);

typedef struct T {
    u8 pad0[4];
    s32 f4;
    u8 pad1[0xC];
    void *f14;
    u8 f18[0x44];
    s32 f5C;
} T;

/* Sets the label element's text and color from the widget state, pulsing between two colors in
   state 5; state 1 hides it. */
void func_L00_00714BE8__pal(T *label) {
    s32 c;
    s32 a;
    s32 t;
    if (label->f4 != 0 && label->f14 != 0) {
        c = 0x80D6CBBE;
        func_L00_006A0AF8(label->f14, label->f18);
        if (label->f4 == 1) {
            gui_element_set_flags_level(label->f14, 1, 0);
            return;
        }
        gui_element_set_flags_level(label->f14, 1, 1);
        a = label->f5C;
        t = label->f4;
        if (a == 0) {
            if (t == 3) {
                c = 0x80808080;
            } else if (t != 4) {
                if (t == 5) {
                    c = ui_color_pulse_mp(0x80D6CBBE, 0x66A6BEFA, 37, 1, 0, 1);
                } else if (t == 6) {
                    c = 0x66A6BEFA;
                }
            }
        } else if (t == 5) {
            c = ui_color_pulse_mp(a, 0x66A6BEFA, 37, 1, 0, 1);
        } else {
            c = a;
        }
        func_L00_006A0BE8((s32)label->f14, c);
    }
}
