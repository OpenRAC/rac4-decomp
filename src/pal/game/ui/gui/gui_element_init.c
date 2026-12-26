#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef union FloatWord {
    u32 bits;
    f32 value;
} FloatWord;
typedef struct Flags {
    u32 active : 1, b1 : 1, mode : 2, b4 : 1, b5 : 1, b6 : 1, b7 : 1, b8 : 1, rest : 23;
} Flags;
typedef struct GuiElement {
    u32 references, reserved;
    const void *methods;
    Flags flags;
    u32 field10;
    FloatWord x, y, width, height, shadow_x, shadow_y, alpha;
    u32 color, shadow_color;
    s32 texture;
    void *field3C;
} GuiElement;
extern u8 gui_element_vtable[];
extern GuiElement *ui_widget_construct(GuiElement *resource);
extern void gui_element_set_alignment(GuiElement *resource, s32 x, s32 y);
/* Constructs a base element with its default flags, centered alignment, position 0.5, 0.5, size
   1 by 1, white color, a second color of 0x40000000 (the shadow), a one-pixel shadow offset and
   alpha 1. */
GuiElement *gui_element_init(GuiElement *element)
{
    Flags flags;
    ui_widget_construct(element);
    flags = element->flags;
    flags.active = 1;
    flags.b1 = 0;
    flags.mode = 3;
    flags.b5 = 0;
    flags.b4 = 0;
    flags.b6 = 0;
    flags.b7 = 0;
    element->field10 = 0;
    element->x.bits = 0;
    element->y.bits = 0;
    element->width.bits = 0;
    element->height.bits = 0;
    element->shadow_x.bits = 0;
    element->shadow_y.bits = 0;
    element->alpha.bits = 0;
    element->methods = gui_element_vtable;
    element->color = 0x80808080;
    element->shadow_color = 0x80808080;
    flags.b8 = 0;
    element->flags = flags;
    gui_element_set_alignment(element, 3, 3);
    element->alpha.value = 1.0f;
    element->x.value = 0.5f;
    element->y.value = 0.5f;
    element->width.value = 1.0f;
    element->height.value = 1.0f;
    element->shadow_x.value = 0.00390625f;
    element->shadow_y.value = 0.0048076925f;
    element->shadow_color = 0x40000000;
    element->color = 0xFFFFFFFF;
    element->texture = -1;
    element->field3C = 0;
    return element;
}
