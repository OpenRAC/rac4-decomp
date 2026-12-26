#include "common.h"
#include "names/levels.h"

extern void func_0069CC48(void *, s32, s32);
extern void func_0069D318(void *, void *);
extern s32 func_0069D408(s32, s32);
extern s32 ui_color_pulse_mp(s32, s32, s32, s32, s32, s32);

typedef struct MpLabel {
    u8 pad0[4];
    s32 state;
    u8 pad1[0xC];
    void *element;
    u8 text[0x44];
    s32 color_override;
} MpLabel;

/* Sets the label element's text and color from the widget state, pulsing between two colors in
   state 5; state 1 hides it. */
void mp_label_update(MpLabel *label) {
    s32 c;
    s32 a;
    s32 t;
    if (label->state != 0 && label->element != 0) {
        c = 0x80D6CBBE;
        func_0069D318(label->element, label->text);
        if (label->state == 1) {
            func_0069CC48(label->element, 1, 0);
            return;
        }
        func_0069CC48(label->element, 1, 1);
        a = label->color_override;
        t = label->state;
        if (a == 0) {
            if (t == 3) {
                c = 0x80808080;
            } else if (t != 4) {
                if (t == 5) {
                    c = ui_color_pulse_mp(0x80D6CBBE, 0x66A6BEFA, 0x2D, 1, 0, 1);
                } else if (t == 6) {
                    c = 0x66A6BEFA;
                }
            }
        } else if (t == 5) {
            c = ui_color_pulse_mp(a, 0x66A6BEFA, 0x2D, 1, 0, 1);
        } else {
            c = a;
        }
        func_0069D408((s32)label->element, c);
    }
}
