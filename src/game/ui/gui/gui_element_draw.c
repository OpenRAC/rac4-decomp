#include "common.h"
#include "names/game.h"

typedef struct GuiElement GuiElement;
typedef struct GuiElementVtable GuiElementVtable;
struct GuiElementVtable {
    char _p0[0x1C];
    void (*draw)(GuiElement *, void *, s32, f32);
};
struct GuiElement {
    char _p0[0x8];
    GuiElementVtable *vtable;
    s32 flags;
    char _p10[0x1C];
    f32 alpha;
};

s32 gui_draw_begin_uploads();
s32 gui_draw_close_section();

/* Draws the element through its draw method when it is visible and its combined alpha is above
   0.001, then restores two render settings if flag 0x4000 is set. */
void gui_element_draw(GuiElement *element, void *rect, s32 context, f32 alpha) {
    f32 temp_f1;
    f32 var_f12;

    var_f12 = alpha;
    if ((element->flags & 1) && (var_f12 > 0.001f)) {
        temp_f1 = element->alpha;
        if (temp_f1 > 0.001f) {
            if (temp_f1 < 0.999f) {
                var_f12 *= temp_f1;
            }
            element->vtable->draw(element, rect, context, var_f12);
        }
    }
    if (element->flags & 0x4000) {
        gui_draw_close_section();
        gui_draw_begin_uploads();
    }
}
