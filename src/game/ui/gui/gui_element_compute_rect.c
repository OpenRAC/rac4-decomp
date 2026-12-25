#include "common.h"
#include "names/game.h"

typedef struct {
    char p0[0xC];
    u32 fC;
    char p10[4];
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
} Src;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
} Dst;

/* Computes the element rectangle from the parent origin plus its position and size; when asked,
   shifts it by its alignment and records the shift after the rectangle. */
void gui_element_compute_rect(Src *element, f32 *origin, Dst *out, s32 apply_alignment) {
    f32 t;
    f32 left;
    f32 right;
    u32 horizontal;
    u32 vertical;
    left = origin[0] + element->f14;
    out->f0 = left;
    out->f4 = origin[1] + element->f18;
    right = left + element->f1C;
    out->f8 = right;
    out->fC = out->f4 + element->f20;
    out->f10 = 0.0f;
    out->f14 = 0.0f;
    if (apply_alignment) {
        horizontal = (element->fC >> 9) & 3;
        vertical = (element->fC >> 11) & 3;
        if (horizontal != 2) {
            if (horizontal == 3) {
                t = element->f1C * 0.5f;
                out->f0 = left - t;
                out->f8 = right - t;
                out->f10 = -t;
            }
        } else {
            out->f0 = left - element->f1C;
            out->f8 = right - element->f1C;
            out->f10 = -element->f1C;
        }
        if (vertical != 2) {
            if (vertical == 3) {
                t = element->f20 * 0.5f;
                out->f4 = out->f4 - t;
                out->fC = out->fC - t;
                out->f14 = -t;
            }
        } else {
            out->f4 = out->f4 - element->f20;
            out->fC = out->fC - element->f20;
            out->f14 = -element->f20;
        }
    }
}
