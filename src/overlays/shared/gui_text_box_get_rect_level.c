#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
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
extern u32 gui_text_box_type_level;
static inline void init(Rect *p)
{
    p->x = 0;
    p->y = 0;
    p->w = 1;
    p->h = 1;
    p->a = 0;
    p->b = 0;
}
/* If the object is of the type identified by `gui_text_box_type_level`, has its virtual method at +0x28 map the
   unit rectangle and returns the resulting x, y, width and height with 1; otherwise returns 0. */
s32 gui_text_box_get_rect_level(GuiElement *object, f32 *x, f32 *y, f32 *w, f32 *h)
{
    Rect unit_rect, mapped_rect;
    if (object->v->supports(object, gui_text_box_type_level)) {
        init(&unit_rect);
        init(&mapped_rect);
        object->v->bounds(object, &unit_rect, &mapped_rect, 1);
        *x = mapped_rect.x;
        *y = mapped_rect.y;
        *w = mapped_rect.w;
        *h = mapped_rect.h;
        return 1;
    }
    return 0;
}
