#include "common.h"
#include "names/pal/levels.h"

extern void gui_element_set_flags_level(void *, s32, s32);
extern void gui_element_set_text_level_pal(void *, void *);
extern s32 gui_element_set_color_level_pal(s32, s32);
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
        gui_element_set_text_level_pal(label->element, label->text);
        if (label->state == 1) {
            gui_element_set_flags_level(label->element, 1, 0);
            return;
        }
        gui_element_set_flags_level(label->element, 1, 1);
        a = label->color_override;
        t = label->state;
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
        gui_element_set_color_level_pal((s32)label->element, c);
    }
}
