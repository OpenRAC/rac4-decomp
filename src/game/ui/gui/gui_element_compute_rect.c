#include "common.h"
#include "names/game.h"

typedef struct {
    char p0[0xC];
    u32 flags;
    char p10[4];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
} GuiElement;

typedef struct {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    f32 shift_x;
    f32 shift_y;
} GuiElementRect;

/* Computes the element rectangle from the parent origin plus its position and size; when asked,
   shifts it by its alignment and records the shift after the rectangle. */
void gui_element_compute_rect(GuiElement *element, f32 *origin, GuiElementRect *out, s32 apply_alignment) {
    f32 t;
    f32 left;
    f32 right;
    u32 horizontal;
    u32 vertical;
    left = origin[0] + element->x;
    out->left = left;
    out->top = origin[1] + element->y;
    right = left + element->width;
    out->right = right;
    out->bottom = out->top + element->height;
    out->shift_x = 0.0f;
    out->shift_y = 0.0f;
    if (apply_alignment) {
        horizontal = (element->flags >> 9) & 3;
        vertical = (element->flags >> 11) & 3;
        if (horizontal != 2) {
            if (horizontal == 3) {
                t = element->width * 0.5f;
                out->left = left - t;
                out->right = right - t;
                out->shift_x = -t;
            }
        } else {
            out->left = left - element->width;
            out->right = right - element->width;
            out->shift_x = -element->width;
        }
        if (vertical != 2) {
            if (vertical == 3) {
                t = element->height * 0.5f;
                out->top = out->top - t;
                out->bottom = out->bottom - t;
                out->shift_y = -t;
            }
        } else {
            out->top = out->top - element->height;
            out->bottom = out->bottom - element->height;
            out->shift_y = -element->height;
        }
    }
}
