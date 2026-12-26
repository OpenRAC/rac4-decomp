#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct GuiElement GuiElement;
typedef struct {
    f32 x, y, w, h, a, b;
} Rect;
typedef struct {
    char pad[0x14];
    s32 (*supports)(GuiElement *, u32);
    char rest[0x10];
    void (*bounds)(GuiElement *, Rect *, Rect *, s32);
} Vtable;
struct GuiElement {
    s32 f0, f4;
    Vtable *v;
};
extern u32 gui_text_box_type;
static inline void init(Rect *p)
{
    p->x = 0;
    p->y = 0;
    p->w = 1;
    p->h = 1;
    p->a = 0;
    p->b = 0;
}
/* If the element is a text box (type id `gui_text_box_type`), asks its bounds method for its rectangle
   inside a unit screen rectangle and writes left, top, right and bottom to the outputs and
   returns 1; otherwise returns 0. */
s32 gui_text_box_get_rect(GuiElement *element, f32 *left, f32 *top, f32 *right, f32 *bottom)
{
    Rect input, output;
    if (element->v->supports(element, gui_text_box_type)) {
        init(&input);
        init(&output);
        element->v->bounds(element, &input, &output, 1);
        *left = output.x;
        *top = output.y;
        *right = output.w;
        *bottom = output.h;
        return 1;
    }
    return 0;
}
